/*
  Red40.h - Conexion WiFi con mensajes en pantalla (programas 17 a 20)
*/
#pragma once
#include <WiFi.h>
#include "Interfaz40.h"

// Intenta conectar durante 15 segundos. Devuelve true si lo logro
inline bool conectarWiFi(Pantalla40 &tft, const char *red, const char *clave) {
  encabezado(tft, "Conectando a WiFi");
  tft.setFont(LETRA_CHICA);
  textoEn(tft, red, 0, 120, tft.width(), 30, C_SUAVE, C_FONDO);

  WiFi.mode(WIFI_STA);
  WiFi.begin(red, clave);
  uint32_t inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 15000) {
    int avance = (millis() - inicio) * 300 / 15000;
    tft.fillRect(90, 170, avance, 10, C_ACENTO);
    delay(100);
  }
  bool ok = WiFi.status() == WL_CONNECTED;
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, ok ? "Conectado" : "Sin conexion: revisa red y clave", 0, 200, tft.width(), 40,
          ok ? C_VERDE : C_ROJO, C_FONDO);
  if (ok) Serial.printf("WiFi listo. IP: %s\n", WiFi.localIP().toString().c_str());
  else Serial.println("No se pudo conectar. El ESP32 solo usa redes de 2.4 GHz.");
  delay(1200);
  return ok;
}
