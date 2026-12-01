// ============================================================================
//  certificados.h  —  PLANTILLA: pega aquí TUS tres archivos de AWS.
// ----------------------------------------------------------------------------
//  Al crear el Thing, AWS te dejó descargar tres archivos. Pega el contenido
//  COMPLETO de cada uno entre las marcas BEGIN/END que le corresponden:
//
//    AWS_CA_RAIZ          <- AmazonRootCA1.pem        (la autoridad de Amazon)
//    AWS_CERT_DISPOSITIVO <- *-certificate.pem.crt    (tu certificado público)
//    AWS_CLAVE_PRIVADA    <- *-private.pem.key        (tu clave: ¡SECRETA!)
//
//  *** ADVERTENCIA ***
//  La clave privada es la identidad de tu dispositivo. Si la subes a un
//  repositorio público, queda comprometida para siempre: cualquiera podrá
//  conectarse a AWS haciéndose pasar por tu ESP32 y el certificado deberá
//  desactivarse y regenerarse. Este archivo, YA RELLENO, no se comparte:
//  está en la lista de .gitignore del repositorio a propósito.
// ============================================================================
#pragma once

// --- 1. Autoridad certificadora raíz de Amazon (AmazonRootCA1.pem) ----------
static const char AWS_CA_RAIZ[] = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF
ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6
b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL
MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv
b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj
ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM
9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw
IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6
VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L
93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm
jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC
AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA
A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI
U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs
N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv
o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU
5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy
rqXRfboQnoZsG4q5WTP468SQvvG5
-----END CERTIFICATE-----
)EOF";

// --- 2. Certificado del dispositivo (xxxx-certificate.pem.crt) --------------
static const char AWS_CERT_DISPOSITIVO[] = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDWTCCAkGgAwIBAgIUaIPDiE8KI6vMzxFcCYEIaPK+A3MwDQYJKoZIhvcNAQEL
BQAwTTFLMEkGA1UECwxCQW1hem9uIFdlYiBTZXJ2aWNlcyBPPUFtYXpvbi5jb20g
SW5jLiBMPVNlYXR0bGUgU1Q9V2FzaGluZ3RvbiBDPVVTMB4XDTI2MTEyNDIyNTA0
MloXDTQ5MTIzMTIzNTk1OVowHjEcMBoGA1UEAwwTQVdTIElvVCBDZXJ0aWZpY2F0
ZTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAMm/hTz9gP2FOpzcursT
Bbh6dx96QYkrWpv8fFEEGMtTQbOCtwTBt3jVUEdvXpIUmQe6kMMFSgdeERcZggtp
IEE3MX/WYrsGbB2LBCWiuFcJ3up9vL3HMrLrfwlfhVxeSYYB9ghxGxCLUR+FT8Dp
cY+91RhCXebb+Dt6mygC+yxN39ufG3LWCqldgpdu9cuq8G8C5EY5zPGflYjMIbzH
gFXJrpgxiHb4uril3g2agbG+AhCAP0yXU3AP2/swsffzBmoGVRKifTRpDu/WZ7zy
prrJnUfemhPnWRIQfaPU9GEjaAKZR+ooxK+lLKomDj/La0Izu4nSwhnUd+1JKIGx
PakCAwEAAaNgMF4wHwYDVR0jBBgwFoAUQR/k8us1kVX9do6bVE/1YUvKCgkwHQYD
VR0OBBYEFHF+oaetvKF5/SQPJpM6BorsDztNMAwGA1UdEwEB/wQCMAAwDgYDVR0P
AQH/BAQDAgeAMA0GCSqGSIb3DQEBCwUAA4IBAQAlhxsmCiqTuvsDmqooVGOaknPD
qpAPv81Nm5AVrNk2gf6+YH9ux6cmKIvxh1m840190UEJDUGKoo+j+9qApnhzam35
6L7euKUNqqRW0rB2GfrrWYc/i2qa+bUIk+JnB0mtyX4wrL0gcGD+4LNUEdTrxUa2
6kCW+vtEp0AuSH5GDEftUiiU2dQZuoTKxwbMH34EH+Uu4sfrk5EiM0yRuJQzlaqk
WhK4YS1kto3KyuGGV5wv3O8/qqxXfpEtdRWqMU0ZiQZasUX01UpgHfhhT1xkCwUY
9aNByMCPPUoj045jovDbq+shwyN8bPYPbWMz1dwiPaIZ0fQY3fwkNWlqXDdX
-----END CERTIFICATE-----
)EOF";

// --- 3. Clave privada del dispositivo (xxxx-private.pem.key) -----------------
static const char AWS_CLAVE_PRIVADA[] = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEpAIBAAKCAQEAyb+FPP2A/YU6nNy6uxMFuHp3H3pBiStam/x8UQQYy1NBs4K3
BMG3eNVQR29ekhSZB7qQwwVKB14RFxmCC2kgQTcxf9ZiuwZsHYsEJaK4Vwne6n28
vccysut/CV+FXF5JhgH2CHEbEItRH4VPwOlxj73VGEJd5tv4O3qbKAL7LE3f258b
ctYKqV2Cl271y6rwbwLkRjnM8Z+ViMwhvMeAVcmumDGIdvi6uKXeDZqBsb4CEIA/
TJdTcA/b+zCx9/MGagZVEqJ9NGkO79ZnvPKmusmdR96aE+dZEhB9o9T0YSNoAplH
6ijEr6UsqiYOP8trQjO7idLCGdR37UkogbE9qQIDAQABAoIBAAWTMEheLPlUfCkn
hFV1Ehxl7fLFuxfiRc+3q2vFtDWyKEegnhQYkkxZgK1oq3FX9l6bTjLFa6VGeSxt
PQW5svV6Y/jHYNUQOV6bn9K2a2ekUy+hp9yKq6D8FveYVyQVSuzUEwtqrLfJUcWQ
NoL7MHMraL8R3mxpubNTEQSLCIvR0oS+WuZ9mushqOtY0zx1MpikaG1g4g/26V2U
xRKP9aSho7aYPGF/b1K3RT6DHYS/cmuoRm10pDP54ReNx8V8b2iqiQ1UG3g2s7Zb
fmlrd483SSUquewOJZ6X8Cqv5NV1N6Zr/8s3aeJQ7LV/yJmAJnLRBgCToB86dhR5
YBBhW4ECgYEA5+//Hygk4rZE+ai/O8EJnzFV9Vz9/uoXKhzZQJAONC7RGEs/5Mws
bb5ybOj11zjoEd6Gt2P/JM+N9f+10oMazhF2e1YrVvwx8Wv40r2KmCYEH1a7MOZw
s8SDpD+4klJvyZgRgaFkbR6vssbE9a0Dew3Q4PwZ8WdwyaLq80dLUzECgYEA3q26
VBjcxygGAn/lyNgamF3nlk9AH+XAfgLmfS/4dKN3wsubsmf2Kwev+/ze5rXEGnJV
956nf0FckfRJ6ro47JBD1u2it1lpBncdOdVwrsj0XzQE3WexfyxAjK+6oXpEoyHH
x4anEREOfjXc6XX6sXI8AXvScZVUFnsSgVA/w/kCgYEA3CGbeP3H7GjkFDRFtDfl
ovLXS7ZD18Jj0/NnevB+mqZoi+83qDbkYBBmV9nPIsL+957FK5+71Dst2HInJrKK
KVTHqA3Dup5H5IP+uD1vIjLKrNfLeIDuLKBx9N0Jl86oDKTI0MjWIP8D8ODYpPfd
mtglDLQZB1aO5ME8z0M2SbECgYAoYr2+btvryth8L5IPQRJhu/Y6jpkEr/ifYgtH
fSHElbksvRy52J0O5NAIFa6fjSvJ2B67UCz0qXgOiI23YprcXLXRDzxJoI+puoS0
bn+HU67ubVLMjPfmJrJ2UZC5pKE6LPA8wbEfKUbFoSM1vE4BTMSRSFG8g+bCRQPw
LAvEkQKBgQDluUyMt9ilY0IEiCYB676wUwVYSBmn7WPcCk8RTxG3RFNREebK2Fxe
aFLVQmmenX9gfzXPYcPeN4FPrvP6bZUrlirmGzOZK07pPVCqp/UNuAehN+YVx6Ff
e9RRXguPi+b+XA+768QUz2Z/DssOM7JN/+FwRpeV9Oj4ZJUpF0LHpg==
-----END RSA PRIVATE KEY-----

)EOF";
