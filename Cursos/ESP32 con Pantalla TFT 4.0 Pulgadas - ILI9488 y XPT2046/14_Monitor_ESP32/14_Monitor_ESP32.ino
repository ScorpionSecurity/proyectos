/*
  14 - Monitor del ESP32
  Muestra modelo, velocidad, memoria y tiempo encendido. No necesita nada extra.
*/
#include "Interfaz40.h"

Pantalla40 tft;
uint32_t ultimo = 0;

void fila(int n, const char *nombre, const char *valor) {
  int y = 48 + n * 32;
  tft.fillRect(10, y, 460, 29, C_PANEL);
  tft.setFont(LETRA_CHICA);
  tft.setTextDatum(middle_left);
  tft.setTextColor(C_SUAVE);
  tft.drawString(nombre, 22, y + 14);
  tft.setTextDatum(middle_right);
  tft.setTextColor(C_TEXTO);
  tft.drawString(valor, 458, y + 14);
}

void dibujarFijos() {
  char v[40];
  encabezado(tft, "Monitor del ESP32");
  snprintf(v, sizeof(v), "%s  rev %d", ESP.getChipModel(), (int)ESP.getChipRevision());
  fila(0, "Chip", v);
  snprintf(v, sizeof(v), "%d a %lu MHz", (int)ESP.getChipCores(), (unsigned long)ESP.getCpuFreqMHz());
  fila(1, "Nucleos", v);
  snprintf(v, sizeof(v), "%lu MB", (unsigned long)(ESP.getFlashChipSize() / 1048576));
  fila(2, "Memoria flash", v);
  snprintf(v, sizeof(v), "%lu KB", (unsigned long)(ESP.getSketchSize() / 1024));
  fila(3, "Tamano del programa", v);
}

void actualizar() {
  char v[40];
  uint32_t total = ESP.getHeapSize(), libre = ESP.getFreeHeap();
  snprintf(v, sizeof(v), "%lu de %lu KB", (unsigned long)(libre / 1024), (unsigned long)(total / 1024));
  fila(4, "RAM libre", v);
  snprintf(v, sizeof(v), "%lu KB", (unsigned long)(ESP.getMinFreeHeap() / 1024));
  fila(5, "RAM libre minima", v);
  uint32_t s = millis() / 1000;
  snprintf(v, sizeof(v), "%02lu:%02lu:%02lu", (unsigned long)(s / 3600), (unsigned long)(s / 60 % 60), (unsigned long)(s % 60));
  fila(6, "Tiempo encendido", v);

  int usado = (uint64_t)(total - libre) * 460 / total;   // Barra de RAM usada
  tft.fillRect(10, 280, usado, 24, C_ACENTO);
  tft.fillRect(10 + usado, 280, 460 - usado, 24, C_PANEL);
  tft.setTextDatum(middle_center);
  tft.setTextColor(C_TEXTO);
  tft.drawString("RAM usada", 240, 292);
}

void setup() {
  iniciarTodo(tft);
  dibujarFijos();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarFijos();
  if (ultimo == 0 || millis() - ultimo >= 1000) {
    ultimo = millis();
    actualizar();
  }
  delay(20);
}
