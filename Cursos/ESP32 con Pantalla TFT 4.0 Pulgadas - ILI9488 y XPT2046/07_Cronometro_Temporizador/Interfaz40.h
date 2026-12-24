/*
  Interfaz40.h - Piezas de interfaz que comparten los programas 04 a 23:
  colores, botones, encabezado y deteccion de "un toque = una accion".
  Los programas estan disenados para pantalla horizontal (480 x 320).
*/
#pragma once
#include "Pantalla40.h"

// Colores del tema (formato RGB565)
const uint16_t C_FONDO  = 0x0862;
const uint16_t C_PANEL  = 0x1926;
const uint16_t C_BORDE  = 0x3A6B;
const uint16_t C_TEXTO  = 0xFFFF;
const uint16_t C_SUAVE  = 0x9D15;
const uint16_t C_ACENTO = 0xFC60;
const uint16_t C_AZUL   = 0x2C7D;
const uint16_t C_VERDE  = 0x2D8B;
const uint16_t C_ROJO   = 0xD9C6;

#define LETRA_CHICA   &fonts::FreeSans9pt7b
#define LETRA_MEDIA   &fonts::FreeSansBold12pt7b
#define LETRA_GRANDE  &fonts::FreeSansBold24pt7b

const int ALTO_TITULO = 36;

struct Boton {
  int x, y, w, h;
  const char *texto;
  uint16_t color;

  bool contiene(int px, int py) const {
    return px >= x && px < x + w && py >= y && py < y + h;
  }
  void dibujar(Pantalla40 &tft, bool activo = false) const {
    tft.fillRoundRect(x, y, w, h, 8, color);
    tft.drawRoundRect(x, y, w, h, 8, activo ? C_TEXTO : C_BORDE);
    tft.setFont(LETRA_MEDIA);
    tft.setTextDatum(middle_center);
    tft.setTextColor(C_TEXTO);
    tft.drawString(texto, x + w / 2, y + h / 2);
  }
};

// Limpia la pantalla y dibuja la barra de titulo
inline void encabezado(Pantalla40 &tft, const char *titulo) {
  tft.fillScreen(C_FONDO);
  tft.fillRect(0, 0, tft.width(), ALTO_TITULO, C_PANEL);
  tft.fillRect(0, ALTO_TITULO - 2, tft.width(), 2, C_ACENTO);
  tft.setFont(LETRA_MEDIA);
  tft.setTextDatum(middle_left);
  tft.setTextColor(C_TEXTO);
  tft.drawString(titulo, 12, ALTO_TITULO / 2 - 1);
}

// Escribe texto borrando antes su zona, para que no se encime
inline void textoEn(Pantalla40 &tft, const char *texto, int x, int y, int w, int h,
                    uint16_t color, uint16_t fondo) {
  tft.fillRect(x, y, w, h, fondo);
  tft.setTextDatum(middle_center);
  tft.setTextColor(color);
  tft.drawString(texto, x + w / 2, y + h / 2);
}

// Devuelve true UNA sola vez por cada toque (al empezar a tocar)
inline bool toqueNuevo(Pantalla40 &tft, int32_t &x, int32_t &y) {
  static bool tocando = false;
  static uint32_t ultimo = 0;
  if (tft.getTouch(&x, &y)) {
    ultimo = millis();
    if (!tocando) {
      tocando = true;
      return true;
    }
  } else if (tocando && millis() - ultimo > 40) {
    tocando = false;  // Se solto de verdad, no fue un parpadeo de la lectura
  }
  return false;
}

// Prepara pantalla + touch. Llamar una vez en setup()
inline void iniciarTodo(Pantalla40 &tft) {
  Serial.begin(115200);
  iniciarPantalla(tft);
  prepararTouch(tft);
}

// Boton BOOT = repetir calibracion. Devuelve true si hay que redibujar
inline bool revisarCalibracion(Pantalla40 &tft) {
  if (digitalRead(PIN_BOOT) != LOW) return false;
  calibrarTouch(tft);
  return true;
}
