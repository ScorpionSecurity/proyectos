/*
  02 - Calibrar el touch y dibujar
  La primera vez pide tocar las 4 esquinas; despues ya queda guardado.
  Boton BOOT del ESP32: vuelve a calibrar.
  Las conexiones estan en la pestana Pantalla40.h
*/
#include "Pantalla40.h"

Pantalla40 tft;

const uint16_t PALETA[] = {TFT_WHITE, TFT_RED, TFT_ORANGE, TFT_YELLOW, TFT_GREEN, TFT_CYAN, TFT_MAGENTA};
const int NUM_COLORES = 7;
const int ALTO_BARRA = 44;

int colorActual = 0;
int xAnterior = -1, yAnterior = -1;

int anchoCelda() { return tft.width() / (NUM_COLORES + 1); }  // +1 = boton BORRAR

void dibujarBarra() {
  int w = anchoCelda();
  for (int i = 0; i < NUM_COLORES; i++) {
    tft.fillRect(i * w, 0, w, ALTO_BARRA, TFT_BLACK);
    tft.fillRoundRect(i * w + 5, 5, w - 10, ALTO_BARRA - 10, 6, PALETA[i]);
    if (i == colorActual) tft.drawRoundRect(i * w + 1, 1, w - 2, ALTO_BARRA - 2, 8, TFT_WHITE);
  }
  int x = NUM_COLORES * w;
  tft.fillRect(x, 0, tft.width() - x, ALTO_BARRA, TFT_DARKGREY);
  tft.setFont(&fonts::Font2);
  tft.setTextDatum(middle_center);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("BORRAR", x + w / 2, ALTO_BARRA / 2);
}

void limpiar() {
  tft.fillScreen(TFT_BLACK);
  dibujarBarra();
}

// Une dos puntos con circulos para que el trazo quede continuo
void trazo(int x0, int y0, int x1, int y1) {
  int pasos = max(max(abs(x1 - x0), abs(y1 - y0)), 1);
  for (int i = 0; i <= pasos; i += 2) {
    tft.fillCircle(x0 + (x1 - x0) * i / pasos, y0 + (y1 - y0) * i / pasos, 2, PALETA[colorActual]);
  }
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla(tft);
  prepararTouch(tft);
  limpiar();
}

void loop() {
  if (digitalRead(PIN_BOOT) == LOW) {
    calibrarTouch(tft);
    limpiar();
  }

  int32_t x, y;
  if (tft.getTouch(&x, &y)) {
    Serial.printf("X=%d  Y=%d\n", (int)x, (int)y);
    if (y < ALTO_BARRA) {
      if (xAnterior < 0) {  // Solo al empezar el toque, no si llegas dibujando
        int i = x / anchoCelda();
        if (i >= NUM_COLORES) limpiar();
        else if (i >= 0) { colorActual = i; dibujarBarra(); }
        while (tft.getTouch(&x, &y)) delay(10);  // Espera a que sueltes
      }
    } else if (y >= ALTO_BARRA + 4) {
      if (xAnterior >= 0) trazo(xAnterior, yAnterior, x, y);
      else tft.fillCircle(x, y, 2, PALETA[colorActual]);
      xAnterior = x;
      yAnterior = y;
    }
  } else {
    xAnterior = yAnterior = -1;
  }
  delay(5);
}
