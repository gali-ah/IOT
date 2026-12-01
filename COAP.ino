#include <WiFi.h>
#include <WiFiUdp.h>
#include <coap-simple.h>

// Credenciales de tu Hotspot móvil de Windows
const char* ssid = "TU_RED_WIFI";
const char* password = "TU_PASSWORD";

// Pin del LED integrado en la ESP32
const int LED_PIN = 2;

WiFiUDP udp;
Coap coap(udp);

// --- Callback para la ruta GET /sensor (Pruebas P1 y P4) ---
void callback_sensor(CoapPacket &packet, IPAddress ip, int port) {
  // Generamos una temperatura aleatoria entre 25.40 y 30.30 °C
  float temp = random(2540, 3031) / 100.0;
  
  char payload[32];
  snprintf(payload, sizeof(payload), "Temp: %.2f C", temp);
  
  Serial.print("[GET /sensor] Enviando -> ");
  Serial.println(payload);

  // Enviamos respuesta 2.05 Content incluyendo el Token recibido (Piggybacked ACK)
  coap.sendResponse(ip, port, packet.messageid, payload, strlen(payload),
                    COAP_CONTENT, COAP_TEXT_PLAIN, packet.token, packet.tokenlen);
}

// --- Callback para la ruta POST /led (Prueba P2) ---
void callback_led(CoapPacket &packet, IPAddress ip, int port) {
  // Extraemos el payload enviado por el cliente
  char cmd[packet.payloadlen + 1];
  memcpy(cmd, packet.payload, packet.payloadlen);
  cmd[packet.payloadlen] = '\0';

  Serial.print("[POST /led] Payload recibido: ");
  Serial.println(cmd);

  // Control físico del LED
  if (strcmp(cmd, "ON") == 0) {
    digitalWrite(LED_PIN, HIGH);
  } else if (strcmp(cmd, "OFF") == 0) {
    digitalWrite(LED_PIN, LOW);
  }

  const char* respuesta = "Estado: OK desde ESP32 CoAP Server";
  
  // Respondemos con 2.05 Content y el mismo Token
  coap.sendResponse(ip, port, packet.messageid, respuesta, strlen(respuesta),
                    COAP_CONTENT, COAP_TEXT_PLAIN, packet.token, packet.tokenlen);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Conexión a la red Wi-Fi
  Serial.print("Conectando a Wi-Fi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado exitosamente!");
  Serial.print("IP asignada a la ESP32: ");
  Serial.println(WiFi.localIP());

  // Registro de endpoints (con 2 argumentos compatibles con tu librería)
  coap.server(callback_sensor, "sensor");
  coap.server(callback_led, "led");

  // Inicia el servidor CoAP en el puerto UDP 5683
  coap.start();
  Serial.println("Servidor CoAP escuchando en puerto UDP 5683...");
}

void loop() {
  // Mantiene a la escucha los paquetes UDP entrantes
  coap.loop();
}