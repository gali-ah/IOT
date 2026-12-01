// ============================================================================
//  Práctica de Laboratorio: ESP32 a AWS IoT Core con MQTT sobre mTLS
//  Reto 1: Telemetría real con DHT22 en GPIO 15
//  Asignatura: Internet de las Cosas (ITIC - ITSOEH)
//  Elaborado por: Prof. Saúl Isaí Soto Ortiz
// ============================================================================

#include <WiFi.h>             // Conexión Wi-Fi de la ESP32
#include <WiFiClientSecure.h> // Cliente TCP con TLS (cifrado + certificados)
#include <PubSubClient.h>     // Cliente MQTT (instalar desde el Gestor de Librerías)
#include <time.h>             // Reloj del sistema y sincronización NTP
#include <DHT.h>              // Sensor DHT22 (Adafruit DHT sensor library)

#include "credenciales.h"     // WIFI_SSID, WIFI_PASSWORD, AWS_ENDPOINT, THING_NAME
#include "certificados.h"     // AWS_CA_RAIZ, AWS_CERT_DISPOSITIVO, AWS_CLAVE_PRIVADA

// ---------------------------------------------------------------------------
//  Constantes del programa
// ---------------------------------------------------------------------------
const int  PIN_LED            = 2;     // LED integrado de la placa (GPIO 2)
const int  PUERTO_MQTTS       = 8883;  // Puerto MQTT seguro de AWS IoT Core
const long GMT_DESPLAZAMIENTO = 0;     // TLS trabaja en UTC: desplazamiento 0
const int  PERIODO_TELEMETRIA = 10000; // Publicar cada 10 s
const int  ESPERA_RECONEXION  = 5000;  // Reintentar conexión cada 5 s

// Configuración del sensor DHT22 en GPIO 15
#define PIN_DHT  15
#define TIPO_DHT DHT11

char topicTelemetria[80];
char topicComandos[80];

WiFiClientSecure canalSeguro;
PubSubClient     clienteMQTT(canalSeguro);
DHT              sensorDHT(PIN_DHT, TIPO_DHT);

// Estado del programa
bool          ledEncendido   = false;
unsigned long contador       = 0;   // Número de mensajes publicados
unsigned long ultimoEnvio    = 0;   // millis() del último envío
unsigned long ultimoIntento  = 0;   // millis() del último intento de conexión

// ---------------------------------------------------------------------------
//  Sincronizar el reloj por NTP.
// ---------------------------------------------------------------------------
bool sincronizarHora() {
  for (int ronda = 1; ronda <= 3; ronda++) {
    configTime(GMT_DESPLAZAMIENTO, 0, "pool.ntp.org", "time.google.com");
    Serial.print("Sincronizando reloj por NTP (intento ");
    Serial.print(ronda);
    Serial.print(") ");

    time_t ahora = time(nullptr);
    int esperas = 0;
    while (ahora < 1700000000 && esperas < 20) {
      delay(500);
      Serial.print(".");
      ahora = time(nullptr);
      esperas++;
    }

    if (ahora >= 1700000000) {
      Serial.println("\nReloj sincronizado: ");
      Serial.println(ctime(&ahora));
      return true;
    }
    Serial.println("\nSin respuesta NTP en esta ronda.");
  }
  Serial.println("[ERROR] No se pudo sincronizar el reloj. Sin hora no hay TLS:");
  Serial.println("        revisa que la red tenga salida a Internet (puerto UDP 123).");
  return false;
}

// ---------------------------------------------------------------------------
//  Callback de comandos: ON / OFF sobre PIN_LED (GPIO 2)
// ---------------------------------------------------------------------------
void alRecibirComando(char* topic, byte* payload, unsigned int longitud) {
  char mensaje[32];
  unsigned int n = min(longitud, (unsigned int)(sizeof(mensaje) - 1));
  for (unsigned int i = 0; i < n; i++) mensaje[i] = (char)payload[i];
  mensaje[n] = '\0';

  Serial.print("Comando recibido en ");
  Serial.print(topic);
  Serial.print(": \"");
  Serial.print(mensaje);
  Serial.println("\"");

  if (strcmp(mensaje, "ON") == 0) {
    ledEncendido = true;
    digitalWrite(PIN_LED, HIGH);
    Serial.println("-> LED ENCENDIDO");
  } else if (strcmp(mensaje, "OFF") == 0) {
    ledEncendido = false;
    digitalWrite(PIN_LED, LOW);
    Serial.println("-> LED APAGADO");
  } else {
    Serial.println("-> Comando no reconocido (se esperaba ON u OFF). Se ignora.");
  }
}

// ---------------------------------------------------------------------------
//  Intentar la conexión MQTT sobre mTLS
// ---------------------------------------------------------------------------
bool conectarAWS() {
  canalSeguro.setCACert(AWS_CA_RAIZ);
  canalSeguro.setCertificate(AWS_CERT_DISPOSITIVO);
  canalSeguro.setPrivateKey(AWS_CLAVE_PRIVADA);

  clienteMQTT.setServer(AWS_ENDPOINT, PUERTO_MQTTS);
  clienteMQTT.setBufferSize(512);
  clienteMQTT.setKeepAlive(60);
  clienteMQTT.setCallback(alRecibirComando);

  Serial.print("Conectando a AWS IoT Core como \"");
  Serial.print(THING_NAME);
  Serial.print("\" ... ");

  if (clienteMQTT.connect(THING_NAME)) {
    Serial.println("¡Conexión mTLS establecida!");
    clienteMQTT.subscribe(topicComandos);
    Serial.print("Suscrito a comandos en: ");
    Serial.println(topicComandos);
    return true;
  }

  Serial.print("falló. rc=");
  Serial.print(clienteMQTT.state());
  char detalleTLS[128] = {0};
  int codigoTLS = canalSeguro.lastError(detalleTLS, sizeof(detalleTLS));
  Serial.print(" | Error TLS código: ");
  Serial.print(codigoTLS);
  if (detalleTLS[0] != '\0') {
    Serial.print(" (");
    Serial.print(detalleTLS);
    Serial.print(")");
  }
  Serial.println();
  Serial.println("  Guía rápida: rc=-2 = no se abrió el canal seguro (certificados,");
  Serial.println("  hora o endpoint); rc=5 = AWS rechazó la identidad (política o");
  Serial.println("  certificado inactivo); rc=2 = Client ID no permitido por la política.");
  return false;
}

// ---------------------------------------------------------------------------
//  Publicar telemetría en JSON usando el DHT22 (GPIO 15)
//  CAMBIA: lectura de temperatura (dht.readTemperature()) y adición de humedad.
//  NO CAMBIA: formato JSON, demás campos, tópico y lógica de envío.
// ---------------------------------------------------------------------------
void publicarTelemetria() {
  float humedadPct   = sensorDHT.readHumidity();
  float temperaturaC = sensorDHT.readTemperature();

  if (isnan(humedadPct) || isnan(temperaturaC)) {
    Serial.println("[ERROR] Fallo al leer el DHT22 en GPIO 15 (NaN). Se omite publicación.");
    return;
  }

  char payload[320];
  snprintf(payload, sizeof(payload),
           "{\"dispositivo\":\"%s\",\"temperatura_c\":%.1f,\"humedad_pct\":%.1f,"
           "\"rssi_dbm\":%d,\"heap_libre\":%u,\"led\":%s,\"contador\":%lu}",
           THING_NAME,
           temperaturaC,
           humedadPct,
           WiFi.RSSI(),
           (unsigned int)ESP.getFreeHeap(),
           ledEncendido ? "true" : "false",
           (unsigned long)(contador + 1));

  if (clienteMQTT.publish(topicTelemetria, payload)) {
    contador++;
    Serial.print("Telemetría #");
    Serial.print(contador);
    Serial.print(" -> ");
    Serial.println(payload);
  } else {
    Serial.println("[ERROR] No se pudo publicar (¿payload mayor que el búfer de 512 B?).");
  }
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  sensorDHT.begin();

  snprintf(topicTelemetria, sizeof(topicTelemetria), "esp32/%s/telemetria", THING_NAME);
  snprintf(topicComandos,   sizeof(topicComandos),   "esp32/%s/comandos",   THING_NAME);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando al Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nWi-Fi conectado. IP local: ");
  Serial.println(WiFi.localIP());

  sincronizarHora();
  conectarAWS();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi perdido. Reconectando...");
    WiFi.reconnect();
    delay(1000);
    return;
  }

  if (!clienteMQTT.connected()) {
    if (millis() - ultimoIntento >= ESPERA_RECONEXION) {
      ultimoIntento = millis();
      conectarAWS();
    }
    return;
  }

  clienteMQTT.loop();

  if (millis() - ultimoEnvio >= PERIODO_TELEMETRIA) {
    ultimoEnvio = millis();
    publicarTelemetria();
  }
}