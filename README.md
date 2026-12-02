# Nodo de Telemetría Seguro: Integración de CoAP, API REST y AWS IoT Core

**Institución:** Instituto Tecnológico Superior del Occidente del Estado de Hidalgo (ITSOEH)  
**Programa Educativo:** Ingeniería en Tecnologías de la Información y Comunicaciones (7° A)  
**Asignatura:** Internet de las Cosas  
**Docente:** Mtro. Saúl Isaí Soto Ortiz  
**Integrantes del equipo:**
* Carlos Granados Montoya
* Sebastián Hernández Ángeles
* Carmen Anahi Cornejo López
* Asael Manuel Otero Reyes
* Galilea Alonso Hernández

---

## 1. Introducción

El diseño de sistemas de Internet de las Cosas (IoT) exige resolver la tensión entre el consumo mínimo de recursos en microcontroladores embebidos, la interoperabilidad con clientes web estándar y la seguridad criptográfica de extremo a extremo al transmitir hacia la nube. Un mismo nodo físico desplegado en campo debe ser capaz de adaptarse a distintos requerimientos de latencia, ancho de banda y exposición en red.

Este repositorio concentra la implementación incremental de un **Nodo de Telemetría Ambiental y Control de Actuadores** basado en el microcontrolador **ESP32**, estructurado en tres fases evolutivas:
1. **Fase 1 (Telemetría ligera con CoAP):** Comunicación máquina a máquina (M2M) de ultra baja sobrecarga sobre UDP en red local (puerto `5683`).
2. **Fase 2 (Interoperabilidad con API REST):** Exposición de sensores físicos (`DHT22` y potenciómetro analógico) y control de actuadores (`LED`) mediante endpoints HTTP/JSON en el puerto `80`, incorporando historial circular en memoria RAM.
3. **Fase 3 (Telemetría segura en AWS IoT Core con mTLS):** Escalamiento hacia infraestructura cloud mediante MQTT v3.1.1 sobre TLS 1.2 (puerto `8883`), empleando autenticación mutua con certificados X.509, políticas de mínimos privilegios y sincronización horaria NTP.

---
## 2. Archivos

La estructura del repositorio está organizada por laboratorio para facilitar su despliegue y replicación:

text
├── fase1_coap/
│   └── servidor_coap_esp32.ino        # Servidor CoAP sobre UDP (rutas /sensor y /led)
├── fase2_api_rest/
│   └── api_rest_esp32.ino             # Servidor HTTP RESTful con ArduinoJson e historial en RAM
├── fase3_aws_iot_core/
│   ├── aws_iot_mtls_dht22.ino         # Cliente MQTT seguro con mTLS, NTP y sensor DHT22
│   ├── credenciales.h.example         # Plantilla de configuración Wi-Fi, Endpoint y Thing Name
│   └── certificados.h.example         # Plantilla para CA Raíz, Certificado X.509 y Clave Privada
├── docs/
│   └── evidencias/                    # Carpeta destinada a capturas de pruebas y diagramas
├── .gitignore                         # Excluye credenciales.h y certificados.h reales por seguridad
└── README.md                          # Documentación técnica integral del proyecto


> *Nota de seguridad:* Por buenas prácticas de ciberseguridad, los archivos reales credenciales.h y certificados.h (que contienen la clave privada RSA *-private.pem.key) están excluidos mediante .gitignore. Para compilar la Fase 3, renombra los archivos .example quitando dicha extensión e inserta tus propias credenciales.

---

## 3. Materiales

### Hardware
* *1x Microcontrolador ESP32 DevKit V1* (Arquitectura Xtensa Dual-Core 32-bit, Wi-Fi 802.11 b/g/n 2.4 GHz, coprocesador criptográfico por hardware).
* *1x Sensor digital de temperatura y humedad DHT22* (o compatible DHT11/DHT22 en GPIO 15).
* *1x Potenciómetro lineal de $10\text{ k}\Omega$* (conectado al ADC1 en GPIO 34 para simular porcentaje de luminosidad).
* *1x Actuador LED* (LED integrado de la placa en GPIO 2 o LED externo con resistencia limitadora de $220\ \Omega$).
* *1x Protoboard y cables jumper Dupont* (macho-macho y macho-hembra).
* *1x Cable Micro-USB / USB-C* de datos para programación y monitoreo serie.

### Software y Servicios Cloud
* *Arduino IDE v2.x* con el paquete de placas esp32 by Espressif Systems.
* *Librerías de Arduino:*
  * CoAP simple library (coap-simple.h)
  * ArduinoJson v7.x (ArduinoJson.h)
  * DHT sensor library by Adafruit + Adafruit Unified Sensor
  * PubSubClient by Nick O'Leary (PubSubClient.h)
* *Clientes de prueba:* Cliente CoAP (Copper / aiocoap / libcoap), Postman / curl / Navegador Web, y Consola de *AWS IoT Core* (Cliente de pruebas MQTT).
  ## 4. Marco Teórico

* *CoAP (Constrained Application Protocol - RFC 7252):* Protocolo de transferencia web especializado para nodos y redes restringidas. Opera sobre *UDP* (puerto 5683) evitando la sobrecarga del three-way handshake de TCP. Emplea un encabezado binario fijo de apenas *4 bytes* y soporta un modelo petición/respuesta con mensajes confirmables (CON) y no confirmables (NON), emparejados mediante Message ID y Token.
* *Arquitectura REST sobre HTTP/1.1:* Estilo arquitectónico basado en recursos identificados por URIs y manipulados mediante verbos estándar (GET, POST). Aunque introduce mayor sobrecarga de cabeceras de texto sobre *TCP* (puerto 80), garantiza interoperabilidad nativa con navegadores web, aplicaciones móviles y sistemas empresariales mediante cargas útiles estructuradas en *JSON*.
* *MQTT sobre TLS 1.2 y Autenticación Mutua (mTLS):* Protocolo ligero de mensajería basado en el patrón *Publicación/Suscripción* desacoplado a través de un broker. En *AWS IoT Core* (puerto 8883), la seguridad se garantiza mediante *mTLS, donde el dispositivo valida la identidad del servidor usando la Autoridad Certificadora Raíz (AmazonRootCA1.pem) y el broker autentica al dispositivo mediante su **Certificado X.509* y su *Clave Privada RSA*.
* *Sincronización Horaria NTP:* Protocolo indispensable para validar la ventana de vigencia (Not Before / Not After) de los certificados digitales X.509 durante el handshake TLS en microcontroladores sin reloj de tiempo real (RTC) respaldado por batería.

---

## 5. Esquema de Funcionamiento

### Diagrama de Arquitectura Evolutiva

text
+-------------------------------------------------------------------+
|                     CAPA FÍSICA (NODO ESP32)                      |
|  [Sensor DHT22: GPIO 15]  [Potenciómetro: GPIO 34]  [LED: GPIO 2] |
+-----------------+------------------------+------------------------+
                  |                        |
        +---------+         +--------------+--------------+
        v                   v                             v
+---------------+   +---------------+           +-------------------+
|    FASE 1     |   |    FASE 2     |           |      FASE 3       |
| Servidor CoAP |   |   API REST    |           |   AWS IoT Core    |
|  UDP : 5683   |   |  TCP/HTTP :80 |           | MQTT + mTLS :8883 |
+-------+-------+   +-------+-------+           +---------+---------+
        |                   |                             |
        v                   v                             v
  Cliente CoAP        Navegador / curl            Broker Cloud AWS
 (GET / POST)         (JSON + Historial)        (X.509 + Topic Pub/Sub)


### Tabla de Conexiones (Pinout ESP32)

| Componente | Pin del Componente | Pin ESP32 | Función / Observación |
| :--- | :--- | :--- | :--- |
| *Sensor DHT22* | VCC / DATA / GND | 3.3V / GPIO 15 / GND | Lectura digital de temperatura ($^\circ\text{C}$) y humedad ($\%$) |
| *Potenciómetro* | Extremos / Cursor | 3.3V y GND / GPIO 34 | Entrada analógica ADC1 (0–4095 mapeado a 0–100% luz) |
| *Actuador LED* | Ánodo (+) / Cátodo (-) | GPIO 2 / GND | LED integrado en placa para señalización y control remoto |

---

## 6. Configuración del Entorno

1. *Preparación de Arduino IDE:*
   * Instalar el soporte para placas ESP32 agregando la URL de índice de tarjetas de Espressif en Archivo > Preferencias.
   * Seleccionar la placa *DOIT ESP32 DEVKIT V1* y velocidad de monitor serie a *115200 baudios*.
2. *Instalación de Librerías:*
   * Desde Programa > Incluir Librería > Administrar Bibliotecas, instalar: CoAP simple library, ArduinoJson, DHT sensor library y PubSubClient.
3. *Configuración de Red Wi-Fi:*
   * Asegurar disponibilidad de una red Wi-Fi en banda de *2.4 GHz* (el hardware del ESP32 no soporta redes de 5 GHz).
4. *Aprovisionamiento en AWS IoT Core (Fase 3):*
   * En la consola de AWS IoT Core, crear un objeto (Thing) llamado ESP32_Nodo_01.
   * Generar automáticamente el certificado del dispositivo, descargar el certificado .pem.crt, la clave privada .pem.key y AmazonRootCA1.pem.
   * Crear y vincular una política de seguridad que autorice iot:Connect para el cliente ESP32_Nodo_01, iot:Publish en esp32/ESP32_Nodo_01/telemetria y iot:Subscribe/iot:Receive en esp32/ESP32_Nodo_01/comandos.
   * Copiar el Endpoint de datos (*-ats.iot.<region>.amazonaws.com) dentro de credenciales.h y pegar los tres bloques PEM en certificados.h.

---

## 7. Código Explicado por Secciones

### Fase 1: Servidor CoAP (servidor_coap_esp32.ino)
* *Manejo seguro del payload UDP (callback_led):* A diferencia de cadenas estándar en C, las tramas UDP recibidas por CoapPacket no incluyen terminador nulo (\0). Por ello, se reserva un arreglo dinámico char cmd[packet.payloadlen + 1], se copian los bytes exactos con memcpy y se añade \0 explícito antes de evaluar strcmp(cmd, "ON").
* *Respuesta correlacionada (coap.sendResponse):* Empareja el packet.messageid y el packet.token entrantes enviando un asentimiento con carga útil (Piggybacked ACK) y código de estado COAP_CONTENT (2.05).

### Fase 2: API REST Embebida (api_rest_esp32.ino)
* *Lectura desacoplada y mapeo ADC (leerSensores):* Valida mediante isnan() que el sensor DHT22 entregue lecturas válidas antes de actualizar el estado global, y escala la resolución de 12 bits del ADC (0..4095) del GPIO 34 a porcentaje (0..100%) mediante map().
* *Enrutamiento y validación JSON (handleLed):* Verifica que la petición POST /api/led contenga cuerpo (server.hasArg("plain")), deserializa con ArduinoJson v7 (JsonDocument), valida el tipo booleano (doc["led"].is<bool>()) y responde con códigos HTTP semánticos (200 OK, 400 Bad Request, 404 Not Found o 503 Service Unavailable).
* *Buffer circular en RAM (loop):* Cada $10\text{ s}$ desplaza un arreglo de estructuras Lectura historial[10] para mantener las últimas 10 muestras disponibles en GET /api/historial sin fragmentar la memoria dinámica (heap).

### Fase 3: Cliente AWS IoT Core con mTLS (aws_iot_mtls_dht22.ino)
* *Sincronización NTP previa al handshake (sincronizarHora):* Invoca configTime(0, 0, "pool.ntp.org", "time.google.com") en UTC hasta que la época Unix supere 1700000000, evitando el rechazo de certificados por fechas inválidas (rc = -2).
* *Configuración mTLS (conectarAWS):* Carga los tres certificados PEM en WiFiClientSecure (setCACert, setCertificate, setPrivateKey), amplía el búfer de PubSubClient a 512 bytes (setBufferSize(512)) para soportar payloads JSON completos y se suscribe automáticamente al tópico de comandos tras conectar.
* *Telemetría enriquecida (publicarTelemetria):* Construye un objeto JSON con métricas ambientales (temperatura_c, humedad_pct) y de diagnóstico del nodo (rssi_dbm, heap_libre, estado del led y contador secuencial).

---
