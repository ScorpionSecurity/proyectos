/*
  13 - Panel de 4 relevadores
  Modulo de 4 relevadores:
    IN1 -> GPIO 4   IN2 -> GPIO 16   IN3 -> GPIO 17   IN4 -> GPIO 22
    VCC -> 5V       GND -> GND
  Muchos modulos se activan con LOW: por eso ACTIVO_BAJO esta en true.

  PELIGRO: si conectas cargas de 127 V, desconecta la corriente antes de tocar
  los cables y pide ayuda a alguien con experiencia. Practica primero con 5 o 12 V.
*/
#include "Interfaz40.h"

Pantalla40 tft;

const bool ACTIVO_BAJO = true;
const int PINES[4] = {4, 16, 17, 22};
const char *NOMBRES[4] = {"Sala", "Cocina", "Patio", "Bomba"};   // Cambia los nombres
bool encendido[4] = {false, false, false, false};
const Boton APAGAR = {130, 272, 220, 40, "Apagar todo", C_ROJO};

int bx(int i) { return 14 + (i % 2) * 230; }
int by(int i) { return 46 + (i / 2) * 112; }

void aplicar(int i) {
  digitalWrite(PINES[i], encendido[i] != ACTIVO_BAJO ? HIGH : LOW);
  int x = bx(i), y = by(i);
  tft.fillRoundRect(x, y, 222, 104, 10, encendido[i] ? C_VERDE : C_PANEL);
  tft.setFont(LETRA_MEDIA);
  tft.setTextDatum(middle_left);
  tft.setTextColor(C_TEXTO);
  tft.drawString(NOMBRES[i], x + 16, y + 34);
  tft.setFont(LETRA_CHICA);
  tft.drawString(encendido[i] ? "Encendido" : "Apagado", x + 16, y + 72);
  // Interruptor
  tft.fillRoundRect(x + 146, y + 34, 62, 32, 16, encendido[i] ? C_ACENTO : C_BORDE);
  tft.fillCircle(x + (encendido[i] ? 192 : 162), y + 50, 13, C_TEXTO);
}

void dibujarTodo() {
  encabezado(tft, "Panel de relevadores");
  for (int i = 0; i < 4; i++) aplicar(i);
  APAGAR.dibujar(tft);
}

void setup() {
  for (int i = 0; i < 4; i++) {   // Que arranquen apagados
    pinMode(PINES[i], OUTPUT);
    digitalWrite(PINES[i], ACTIVO_BAJO ? HIGH : LOW);
  }
  iniciarTodo(tft);
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (APAGAR.contiene(x, y)) {
      for (int i = 0; i < 4; i++) { encendido[i] = false; aplicar(i); }
    }
    for (int i = 0; i < 4; i++) {
      if (x >= bx(i) && x < bx(i) + 222 && y >= by(i) && y < by(i) + 104) {
        encendido[i] = !encendido[i];
        aplicar(i);
      }
    }
  }
  delay(10);
}
