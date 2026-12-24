/*
  19 - Servidor web: controla la pantalla desde el celular
  1. Escribe tu red WiFi abajo (no subas tu clave a GitHub).
  2. Abre en el navegador la direccion IP que aparece en la pantalla.
  El celular debe estar en la misma red. No tiene contrasena: usalo solo en tu red local.
*/
#include <WebServer.h>
#include "Red40.h"

const char *WIFI_RED   = "TU_RED_WIFI";
const char *WIFI_CLAVE = "TU_CLAVE";
const int PIN_SALIDA = 2;

Pantalla40 tft;
WebServer servidor(80);
const Boton LED_BTN = {120, 250, 240, 54, "Cambiar LED", C_AZUL};
bool led = false;
String mensaje = "Escribe un mensaje desde tu celular";

const char PAGINA[] = R"HTML(<!DOCTYPE html><html lang="es"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP32 Pantalla 4.0</title>
<style>body{font-family:sans-serif;background:#0b0f14;color:#fff;max-width:420px;margin:auto;padding:24px}
input,button{width:100%;box-sizing:border-box;font-size:18px;padding:14px;margin:8px 0;border:0;border-radius:10px}
button{background:#ff8c00;font-weight:bold}</style></head><body><h1>Pantalla 4.0</h1>
<form action="/led" method="post"><button>Cambiar LED</button></form>
<form action="/mensaje" method="post"><input name="t" maxlength="40" placeholder="Mensaje sin acentos" required>
<button>Enviar a la pantalla</button></form></body></html>)HTML";

void mostrarEstado() {
  tft.setFont(LETRA_CHICA);
  textoEn(tft, mensaje.c_str(), 10, 110, 460, 60, C_TEXTO, C_PANEL);
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, led ? "LED encendido" : "LED apagado", 100, 190, 280, 40, led ? C_VERDE : C_SUAVE, C_FONDO);
}

void dibujarTodo() {
  char texto[50];
  encabezado(tft, "Servidor web");
  snprintf(texto, sizeof(texto), "Abre:  http://%s", WiFi.localIP().toString().c_str());
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, texto, 0, 50, 480, 40, C_ACENTO, C_FONDO);
  LED_BTN.dibujar(tft);
  mostrarEstado();
}

void cambiarLed() {
  led = !led;
  digitalWrite(PIN_SALIDA, led);
  mostrarEstado();
}

void volverAlInicio() {
  servidor.sendHeader("Location", "/");
  servidor.send(303, "text/plain", "");
}

void setup() {
  pinMode(PIN_SALIDA, OUTPUT);
  iniciarTodo(tft);
  conectarWiFi(tft, WIFI_RED, WIFI_CLAVE);

  servidor.on("/", HTTP_GET, []() { servidor.send(200, "text/html", PAGINA); });
  servidor.on("/led", HTTP_POST, []() { cambiarLed(); volverAlInicio(); });
  servidor.on("/mensaje", HTTP_POST, []() {
    mensaje = servidor.arg("t").substring(0, 40);
    mostrarEstado();
    volverAlInicio();
  });
  servidor.begin();
  dibujarTodo();
}

void loop() {
  servidor.handleClient();
  if (revisarCalibracion(tft)) dibujarTodo();
  int32_t x, y;
  if (toqueNuevo(tft, x, y) && LED_BTN.contiene(x, y)) cambiarLed();
  delay(2);
}
