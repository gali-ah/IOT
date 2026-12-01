// ==========================================================
// API REST en ESP32 - Practica Tema 4.3 (DHT22 + Potenciometro)
// ==========================================================
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <ArduinoJson.h>

// --- Credenciales Wi-Fi (2.4 GHz) y nombre del nodo ---
const char* ssid        = "TU_SSID_WIFI";
const char* password    = "TU_PASSWORD_WIFI";
const char* NOMBRE_NODO = "esp32-carlos";

// --- Pines y objetos ---
#define PIN_DHT 15
#define PIN_POT 34   // Entrada analogica del potenciometro (simula luz_pct)
#define PIN_LED 2
#define TIPO_DHT DHT22

DHT dht(PIN_DHT, TIPO_DHT);
WebServer server(80);

// --- Estado compartido ---
float temperatura  = 0;
float humedad      = 0;
int   luzPct       = 0;
bool  ledEncendido = false;

// --- Historial en memoria (ultimas 10 lecturas) ---
struct Lectura { float t, h; int luz; unsigned long seg; };
Lectura historial[10];
int histTotal = 0;

// --- Lectura de sensores ---
bool leerSensores() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    return false; // Si el DHT22 no respondio
  }

  temperatura = t;
  humedad     = h;
  // Lee el ADC (0..4095) del potenciometro y lo convierte a 0..100%
  luzPct      = map(analogRead(PIN_POT), 0, 4095, 0, 100);
  return true;
}

// --- Helper para enviar respuestas JSON ---
void enviarJSON(int codigo, JsonDocument& doc) {
  String cuerpo;
  serializeJson(doc, cuerpo);
  server.send(codigo, "application/json", cuerpo);
}

// --- GET /api ---
void handleIndice() {
  Serial.println("GET /api");
  JsonDocument doc;
  doc["api"]         = "API REST de sensores ESP32";
  doc["version"]     = "1.0";
  doc["dispositivo"] = NOMBRE_NODO;
  JsonArray rutas = doc["endpoints"].to<JsonArray>();
  rutas.add("GET /api/estado");
  rutas.add("GET /api/sensores");
  rutas.add("GET /api/sensores/temperatura");
  rutas.add("GET /api/historial");
  rutas.add("POST /api/led {\"led\":true}");
  enviarJSON(200, doc);
}

// --- GET /api/estado ---
void handleEstado() {
  Serial.println("GET /api/estado");
  JsonDocument doc;
  doc["dispositivo"] = NOMBRE_NODO;
  doc["ip"]          = WiFi.localIP().toString();
  doc["rssi_dbm"]    = WiFi.RSSI();
  doc["heap_libre"]  = ESP.getFreeHeap();
  doc["uptime_s"]    = millis() / 1000;
  enviarJSON(200, doc);
}

// --- GET /api/sensores ---
void handleSensores() {
  Serial.println("GET /api/sensores");
  if (!leerSensores()) {
    JsonDocument doc;
    doc["error"] = "sensor no disponible, intenta de nuevo";
    enviarJSON(503, doc);
    return;
  }
  JsonDocument doc;
  doc["dispositivo"]   = NOMBRE_NODO;
  doc["temperatura_c"] = temperatura;
  doc["humedad_pct"]   = humedad;
  doc["luz_pct"]       = luzPct;
  doc["led"]           = ledEncendido;
  doc["uptime_s"]      = millis() / 1000;
  enviarJSON(200, doc);
}

// --- GET /api/sensores/temperatura ---
void handleTemperatura() {
  Serial.println("GET /api/sensores/temperatura");
  if (!leerSensores()) {
    JsonDocument doc;
    doc["error"] = "sensor no disponible";
    enviarJSON(503, doc);
    return;
  }
  JsonDocument doc;
  doc["temperatura_c"] = temperatura;
  enviarJSON(200, doc);
}

// --- GET /api/historial ---
void handleHistorial() {
  Serial.println("GET /api/historial");
  JsonDocument doc;
  JsonArray arr = doc["historial"].to<JsonArray>();
  for (int i = 0; i < histTotal; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["temperatura_c"] = historial[i].t;
    o["humedad_pct"]   = historial[i].h;
    o["luz_pct"]       = historial[i].luz;
    o["uptime_s"]      = historial[i].seg;
  }
  enviarJSON(200, doc);
}

// --- POST /api/led ---
void handleLed() {
  Serial.println("POST /api/led");
  if (!server.hasArg("plain")) {
    JsonDocument e;
    e["error"] = "se esperaba JSON {\"led\":true}";
    enviarJSON(400, e);
    return;
  }

  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) {
    JsonDocument e;
    e["error"] = "JSON invalido";
    enviarJSON(400, e);
    return;
  }

  if (!doc["led"].is<bool>()) {
    JsonDocument e;
    e["error"] = "falta el campo led (true/false)";
    enviarJSON(400, e);
    return;
  }

  ledEncendido = doc["led"];
  digitalWrite(PIN_LED, ledEncendido ? HIGH : LOW);

  JsonDocument r;
  r["led"] = ledEncendido;
  enviarJSON(200, r);
}

// --- 404 Not Found ---
void handleNoEncontrada() {
  Serial.println("404: " + server.uri());
  JsonDocument doc;
  doc["error"] = "ruta no encontrada";
  doc["ruta"]  = server.uri();
  enviarJSON(404, doc);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Conectando a Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado a la red");
  Serial.print("Tu API vive en: http://");
  Serial.println(WiFi.localIP());

  server.on("/api", HTTP_GET, handleIndice);
  server.on("/api/estado", HTTP_GET, handleEstado);
  server.on("/api/sensores", HTTP_GET, handleSensores);
  server.on("/api/sensores/temperatura", HTTP_GET, handleTemperatura);
  server.on("/api/historial", HTTP_GET, handleHistorial);
  server.on("/api/led", HTTP_POST, handleLed);
  server.onNotFound(handleNoEncontrada);

  server.begin();
  Serial.println("Servidor HTTP iniciado (puerto 80)");
}

unsigned long ultimaLectura = 0;

void loop() {
  server.handleClient();

  if (millis() - ultimaLectura >= 10000) {
    ultimaLectura = millis();
    if (leerSensores()) {
      if (histTotal < 10) histTotal++;
      for (int i = 0; i < 9; i++) {
        historial[i] = historial[i + 1];
      }
      historial[9] = { temperatura, humedad, luzPct, millis() / 1000 };
    }
  }
}