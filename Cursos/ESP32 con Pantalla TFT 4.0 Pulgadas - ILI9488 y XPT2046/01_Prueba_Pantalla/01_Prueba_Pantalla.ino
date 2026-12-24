/*
  01 - Prueba de la pantalla y del touch (sin calibrar)
  Muestra barras de color y las lecturas crudas del touch.
  Las conexiones estan en la pestana Pantalla40.h
*/
#include "Pantalla40.h"

Pantalla40 tft;

void setup() {
  Serial.begin(115200);
  iniciarPantalla(tft);

  const uint16_t colores[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_WHITE, TFT_BLACK};
  const char *nombres[] = {"ROJO", "VERDE", "AZUL", "AMARILLO", "BLANCO", "NEGRO"};
  int ancho = tft.width() / 6;

  tft.setFont(&fonts::Font2);
  tft.setTextDatum(middle_center);
  for (int i = 0; i < 6; i++) {
    tft.fillRect(i * ancho, 0, ancho, 180, colores[i]);
    tft.setTextColor((i == 2 || i == 5) ? TFT_WHITE : TFT_BLACK);
    tft.drawString(nombres[i], i * ancho + ancho / 2, 90);
  }
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_WHITE);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  tft.drawString("Toca la pantalla", tft.width() / 2, 215);
  Serial.println("Pantalla lista. Toca la pantalla para ver lecturas.");
}

void loop() {
  lgfx::touch_point_t p;
  if (tft.getTouchRaw(&p, 1)) {
    char texto[48];
    snprintf(texto, sizeof(texto), "   X crudo: %d   Y crudo: %d   ", (int)p.x, (int)p.y);
    tft.drawString(texto, tft.width() / 2, 265);
    Serial.println(texto);
  }
  delay(50);
}
