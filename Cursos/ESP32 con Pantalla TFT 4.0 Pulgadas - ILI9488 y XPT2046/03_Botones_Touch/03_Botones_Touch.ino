/*
  03 - Botones en pantalla: prende/apaga el LED azul del ESP32 (GPIO 2)
  y cambia el brillo de la pantalla. Sirve de base para tus proyectos.
  Boton BOOT del ESP32: vuelve a calibrar.
  Las conexiones estan en la pestana Pantalla40.h
*/
#include "Pantalla40.h"

Pantalla40 tft;

const int PIN_SALIDA = 2;  // LED integrado en muchas placas DevKit

struct Boton {
  int x, y, w, h;
  bool contiene(int px, int py) const {
    return px >= x && px < x + w && py >= y && py < y + h;
  }
};

Boton btnLed   = {40, 80, 400, 90};
Boton btnMenos = {40, 220, 100, 70};
Boton btnMas   = {340, 220, 100, 70};

bool ledEncendido = false;
int brillo = 200;
bool tocabaAntes = false;

void dibujarBoton(const Boton &b, const char *texto, uint16_t color) {
  tft.fillRoundRect(b.x, b.y, b.w, b.h, 12, color);
  tft.drawRoundRect(b.x, b.y, b.w, b.h, 12, TFT_WHITE);
  tft.setTextColor(TFT_WHITE);
  tft.drawString(texto, b.x + b.w / 2, b.y + b.h / 2);
}

void mostrarLed() {
  dibujarBoton(btnLed, ledEncendido ? "LED ENCENDIDO" : "LED APAGADO", ledEncendido ? TFT_DARKGREEN : TFT_MAROON);
}

void mostrarBrillo() {
  char texto[24];
  snprintf(texto, sizeof(texto), "Brillo %d%%", brillo * 100 / 255);
  tft.fillRect(145, 235, 190, 40, TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.drawString(texto, 240, 255);
}

void dibujarTodo() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(middle_center);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  tft.setTextColor(TFT_CYAN);
  tft.drawString("Control con ESP32", 240, 35);
  mostrarLed();
  dibujarBoton(btnMenos, "-", TFT_NAVY);
  dibujarBoton(btnMas, "+", TFT_NAVY);
  mostrarBrillo();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SALIDA, OUTPUT);
  iniciarPantalla(tft);
  prepararTouch(tft);
  dibujarTodo();
}

void loop() {
  if (digitalRead(PIN_BOOT) == LOW) {
    calibrarTouch(tft);
    dibujarTodo();
  }

  int32_t x, y;
  bool toca = tft.getTouch(&x, &y);
  if (toca && !tocabaAntes) {  // Actua una sola vez por toque
    if (btnLed.contiene(x, y)) {
      ledEncendido = !ledEncendido;
      digitalWrite(PIN_SALIDA, ledEncendido);
      mostrarLed();
    } else if (btnMenos.contiene(x, y) || btnMas.contiene(x, y)) {
      brillo = constrain(brillo + (btnMas.contiene(x, y) ? 25 : -25), 30, 255);
      tft.setBrightness(brillo);
      mostrarBrillo();
    }
  }
  tocabaAntes = toca;
  delay(30);
}
