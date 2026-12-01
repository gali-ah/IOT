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
