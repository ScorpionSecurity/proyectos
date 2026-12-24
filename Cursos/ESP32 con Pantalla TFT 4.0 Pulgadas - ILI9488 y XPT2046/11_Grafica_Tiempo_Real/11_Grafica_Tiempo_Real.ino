/*
  11 - Grafica en tiempo real (osciloscopio sencillo)
  Grafica la senal del GPIO 34 (0 a 3.3 V). Mismo cableado que el programa 10.
  Sirve para senales lentas: sensores, potenciometros, etc.
*/
#include "Interfaz40.h"

Pantalla40 tft;
LGFX_Sprite lienzo(&tft);

const int PIN_SENSOR = 34;
const int W = 420, H = 190;
const Boton PAUSA = {10, 270, 140, 42, "Pausa", C_ROJO};
const Boton VELOC = {165, 270, 150, 42, "Velocidad", C_AZUL};

uint16_t datos[W];
bool pausado = false;
const int PAUSA_MS[3] = {5, 20, 60};
int velocidad = 1;

void dibujarGrafica() {
  lienzo.fillScreen(TFT_BLACK);
  for (int x = 0; x < W; x += 42) lienzo.drawFastVLine(x, 0, H, C_BORDE);
  for (int y = 0; y < H; y += 38) lienzo.drawFastHLine(0, y, W, C_BORDE);
  for (int i = 1; i < W; i++) {
    int y0 = H - 1 - datos[i - 1] * (H - 1) / 4095;
    int y1 = H - 1 - datos[i] * (H - 1) / 4095;
    lienzo.drawLine(i - 1, y0, i, y1, TFT_GREEN);
  }
  lienzo.pushSprite(50, 50);
}

void dibujarTodo() {
  encabezado(tft, "Grafica en tiempo real");
  tft.setFont(&fonts::Font2);
  tft.setTextDatum(middle_right);
  tft.setTextColor(C_SUAVE);
  tft.drawString("3.3V", 45, 56);
  tft.drawString("1.65", 45, 145);
  tft.drawString("0V", 45, 234);
  PAUSA.dibujar(tft, pausado);
  VELOC.dibujar(tft);
}

void setup() {
  iniciarTodo(tft);
  analogReadResolution(12);
  lienzo.setColorDepth(8);
  if (!lienzo.createSprite(W, H)) Serial.println("No alcanzo la memoria para el sprite");
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (PAUSA.contiene(x, y)) { pausado = !pausado; PAUSA.dibujar(tft, pausado); }
    if (VELOC.contiene(x, y)) velocidad = (velocidad + 1) % 3;
  }

  if (!pausado) {
    const int NUEVOS = 4;   // Recorre la grafica 4 puntos por cuadro
    memmove(datos, datos + NUEVOS, (W - NUEVOS) * sizeof(datos[0]));
    for (int i = W - NUEVOS; i < W; i++) {
      datos[i] = analogRead(PIN_SENSOR);
      delay(PAUSA_MS[velocidad]);
    }
    dibujarGrafica();
    char texto[24];
    snprintf(texto, sizeof(texto), "%.2f V", datos[W - 1] * 3.3 / 4095);
    tft.setFont(LETRA_MEDIA);
    textoEn(tft, texto, 340, 272, 130, 38, C_ACENTO, C_FONDO);
  } else {
    delay(20);
  }
}
