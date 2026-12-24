/*
  20 - Panel MQTT (para Node-RED, Home Assistant, etc.)
  Libreria: PubSubClient (de Nick O'Leary)

  Temas (ID es unico de tu ESP32 y se ve en la pantalla):
    pantalla40/ID/boton1 .. boton3   publica ON u OFF al tocar
    pantalla40/ID/mensaje            lo que mandes aqui se ve en la pantalla

  El broker de ejemplo es PUBLICO: cualquiera puede leer y escribir. Solo es para pruebas;
  para controlar equipos reales usa tu propio broker con usuario y clave.
*/
#include <PubSubClient.h>
#include "Red40.h"

const char *WIFI_RED   = "TU_RED_WIFI";
const char *WIFI_CLAVE = "TU_CLAVE";
const char *BROKER = "broker.hivemq.com";
const int PUERTO = 1883;

Pantalla40 tft;
WiFiClient red;
PubSubClient mqtt(red);
String base;                 // pantalla40/ID
bool estado[3] = {false, false, false};
uint32_t ultimoIntento = 0;
bool conectadoAntes = false;

Boton boton(int i) {
  static const char *nombres[3] = {"Boton 1", "Boton 2", "Boton 3"};
  return {12 + i * 156, 90, 144, 90, nombres[i], estado[i] ? C_VERDE : C_PANEL};
}

void mostrarMensaje(const char *texto) {
  tft.setFont(LETRA_CHICA);
  textoEn(tft, texto, 12, 225, 456, 60, C_TEXTO, C_PANEL);
}

void mostrarConexion() {
  tft.setFont(LETRA_CHICA);
  textoEn(tft, mqtt.connected() ? "Conectado" : "Sin broker", 350, 4, 125, 26,
          mqtt.connected() ? C_VERDE : C_ROJO, C_PANEL);
}

void dibujarTodo() {
  encabezado(tft, "Panel MQTT");
  tft.setFont(LETRA_CHICA);
  textoEn(tft, base.c_str(), 0, 48, 480, 30, C_ACENTO, C_FONDO);
  for (int i = 0; i < 3; i++) boton(i).dibujar(tft);
  tft.setFont(LETRA_CHICA);
  textoEn(tft, "Ultimo mensaje recibido", 0, 192, 480, 30, C_SUAVE, C_FONDO);
  mostrarMensaje("---");
  mostrarConexion();
}

void alRecibir(char *tema, byte *datos, unsigned int largo) {
  char texto[41];
  unsigned int n = largo < 40 ? largo : 40;
  memcpy(texto, datos, n);
  texto[n] = 0;
  Serial.printf("%s: %s\n", tema, texto);
  mostrarMensaje(texto);
}

void mantenerConexion() {
  if (!mqtt.connected() && WiFi.status() == WL_CONNECTED &&
      (ultimoIntento == 0 || millis() - ultimoIntento > 5000)) {
    ultimoIntento = millis();
    if (mqtt.connect(base.c_str())) mqtt.subscribe((base + "/mensaje").c_str());
  }
  mqtt.loop();
  if (mqtt.connected() != conectadoAntes) {
    conectadoAntes = mqtt.connected();
    mostrarConexion();
  }
}

void setup() {
  iniciarTodo(tft);
  conectarWiFi(tft, WIFI_RED, WIFI_CLAVE);
  char id[24];   // Los 3 ultimos bytes de la MAC distinguen a cada ESP32
  snprintf(id, sizeof(id), "pantalla40/%06lx", (unsigned long)((ESP.getEfuseMac() >> 24) & 0xFFFFFF));
  base = id;
  mqtt.setServer(BROKER, PUERTO);
  mqtt.setCallback(alRecibir);
  dibujarTodo();
}

void loop() {
  mantenerConexion();
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    for (int i = 0; i < 3; i++) {
      if (boton(i).contiene(x, y) && mqtt.connected()) {
        estado[i] = !estado[i];
        String tema = base + "/boton" + String(i + 1);
        mqtt.publish(tema.c_str(), estado[i] ? "ON" : "OFF");
        boton(i).dibujar(tft);
      }
    }
  }
  delay(5);
}
