/*
 ============================================================================
  LECCIÓN 4 - Gráficos: figuras, íconos y animación sin parpadeo
 ============================================================================
  Objetivo:
    Dibujar con primitivas (líneas, rectángulos, círculos, triángulos),
    construir íconos propios y animar sin que la pantalla parpadee.

  Qué hace:
    - Arriba: una fila de íconos dibujados solo con figuras.
    - En medio: una barra de progreso que se llena y se vacía.
    - Abajo: una pelota que rebota dentro de una "ventana" animada con
      un lienzo en memoria (GFXcanvas16).

  Conceptos:
    - Primitivas de Adafruit GFX: drawLine, fillRect, fillRoundRect,
      fillCircle, fillTriangle...
    - Funciones con parámetros para reutilizar dibujos (íconos).
    - Parpadeo: ocurre cuando BORRAMOS y DIBUJAMOS directo en pantalla.
      Solución: dibujar en un lienzo en la RAM y enviarlo de una sola vez.
    - Memoria: un lienzo de 200 x 70 píxeles a 16 bits ocupa 28 000 bytes.

  Archivos: L04_Graficos.ino + placa.h
 ============================================================================
*/
#include "placa.h"

// ---------------------------------------------------------------------------
// Íconos: cada uno recibe el centro (cx, cy) y un color
// ---------------------------------------------------------------------------
void iconoCasa(int cx, int cy, uint16_t c) {
  tft.fillTriangle(cx - 12, cy - 1, cx, cy - 12, cx + 12, cy - 1, c);   // techo
  tft.fillRect(cx - 9, cy - 1, 18, 12, c);                              // muros
  tft.fillRect(cx - 2, cy + 4, 5, 7, C_FONDO);                          // puerta
}

void iconoSol(int cx, int cy, uint16_t c) {
  tft.fillCircle(cx, cy, 5, c);
  for (int k = 0; k < 8; k++) {                 // 8 rayos, uno cada 45°
    float a = k * PI / 4;
    tft.drawLine(cx + cos(a) * 8, cy + sin(a) * 8, cx + cos(a) * 12, cy + sin(a) * 12, c);
  }
}

void iconoTermometro(int cx, int cy, uint16_t c) {
  tft.fillRoundRect(cx - 3, cy - 12, 7, 18, 3, c);   // tubo
  tft.fillCircle(cx, cy + 7, 6, c);                   // bulbo
  tft.fillRect(cx - 1, cy - 9, 3, 12, C_FONDO);       // interior vacío
}

void iconoGota(int cx, int cy, uint16_t c) {
  tft.fillTriangle(cx, cy - 12, cx - 7, cy + 2, cx + 7, cy + 2, c);
  tft.fillCircle(cx, cy + 3, 7, c);
}

void iconoBateria(int cx, int cy, uint16_t c) {
  tft.drawRoundRect(cx - 13, cy - 7, 24, 14, 3, c);
  tft.fillRect(cx + 11, cy - 3, 3, 6, c);             // borne
  tft.fillRect(cx - 10, cy - 4, 14, 8, c);            // carga ~70 %
}

// ---------------------------------------------------------------------------
// Barra de progreso: borde fijo + relleno proporcional
// ---------------------------------------------------------------------------
const int BX = 30, BY = 108, BW = 260, BH = 18;

void dibujarBarra(int porcentaje) {
  int lleno = map(porcentaje, 0, 100, 0, BW - 4);
  tft.fillRoundRect(BX + 2, BY + 2, lleno, BH - 4, 6, C_ACENTO);              // parte llena
  tft.fillRoundRect(BX + 2 + lleno, BY + 2, BW - 4 - lleno, BH - 4, 6, C_SUP); // parte vacía
  char buf[8];
  snprintf(buf, sizeof(buf), "%d%%", porcentaje);
  tft.fillRect(BX, BY + BH + 4, BW, 20, C_FONDO);
  textoEnCaja(buf, BX, BY + BH + 4, BW, 20, C_TEXTO, &FreeSans9pt7b);
}

// ---------------------------------------------------------------------------
// Animación con lienzo en memoria
// ---------------------------------------------------------------------------
const int LX = 60, LY = 160, LW = 200, LH = 70;   // posición y tamaño del lienzo
GFXcanvas16 lienzo(LW, LH);                       // 200 x 70 píxeles en RAM
float px = 30, py = 20, vx = 2.6, vy = 1.9;       // posición y velocidad de la pelota

void dibujarCuadroAnimacion() {
  // 1) Dibujar TODO en el lienzo (la pantalla no se toca todavía)
  lienzo.fillScreen(C_SUP);
  lienzo.drawRect(0, 0, LW, LH, C_BORDE);
  lienzo.fillCircle(px, py, 10, C_NARANJA);
  lienzo.fillCircle(px - 3, py - 3, 3, C_TEXTO);   // brillo

  // 2) Enviar el lienzo completo a la pantalla de una sola vez
  tft.drawRGBBitmap(LX, LY, lienzo.getBuffer(), LW, LH);

  // 3) Física sencilla: mover y rebotar en los bordes
  px += vx;
  py += vy;
  if (px < 11 || px > LW - 11) vx = -vx;
  if (py < 11 || py > LH - 11) vy = -vy;
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  tft.fillScreen(C_FONDO);

  texto("Graficos", 20, 30, C_TEXTO, &FreeSansBold12pt7b);

  // Fila de íconos con su color
  iconoCasa(50, 66, C_ACENTO);
  iconoSol(105, 66, C_NARANJA);
  iconoTermometro(160, 64, C_ROJO);
  iconoGota(215, 66, C_ACENTO);
  iconoBateria(270, 66, C_VERDE);

  tft.drawRoundRect(BX, BY, BW, BH, 8, C_BORDE);   // marco de la barra
}

void loop() {
  static unsigned long tBarra = 0, tAnim = 0;
  static int progreso = 0, paso = 2;

  if (millis() - tBarra >= 60) {          // barra: ~16 veces por segundo
    tBarra = millis();
    progreso += paso;
    if (progreso >= 100 || progreso <= 0) paso = -paso;
    dibujarBarra(constrain(progreso, 0, 100));
  }

  if (millis() - tAnim >= 25) {           // animación: ~40 cuadros por segundo
    tAnim = millis();
    dibujarCuadroAnimacion();
  }
}

/*
  EJERCICIOS
  1. Diseña tu propio ícono (una nube, un candado, un foco...).
  2. Agrega una segunda pelota de otro color dentro del mismo lienzo.
  3. Experimento: dibuja la pelota directo con tft (borrando con fillRect y
     dibujando con fillCircle) y compara el parpadeo con la versión del lienzo.
*/
