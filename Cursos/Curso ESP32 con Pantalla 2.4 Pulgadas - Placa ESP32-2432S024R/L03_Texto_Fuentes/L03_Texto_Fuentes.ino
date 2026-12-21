/*
 ============================================================================
  LECCIÓN 3 - Texto, fuentes y colores
 ============================================================================
  Objetivo:
    Dominar el texto: tamaños, fuentes, alineación (izquierda, centro,
    derecha) y valores que cambian sin parpadeo.

  Qué hace:
    Pantalla de "ficha técnica": título, una tabla de etiquetas y valores
    alineados a la derecha, y un valor grande que cambia cada medio segundo.

  Conceptos:
    - FreeFonts: el cursor marca la LÍNEA BASE, no la esquina superior.
    - getTextBounds(): mide el texto ANTES de dibujarlo (para centrar o
      alinear a la derecha). Revisa textoEnCaja() y textoDer() en placa.h.
    - snprintf(): construir textos con números ("%d", "%.1f", "%02d").
    - Colores RGB565: 65 536 colores en 16 bits.

  Archivos: L03_Texto_Fuentes.ino + placa.h
 ============================================================================
*/
#include "placa.h"

// Zona del valor que cambia (la reutilizamos para borrar y redibujar)
const int VALOR_X = 20, VALOR_Y = 150, VALOR_W = 280, VALOR_H = 60;

void dibujarFicha() {
  tft.fillScreen(C_FONDO);

  // --- Título y línea base visible (para explicar el concepto) ---
  texto("Ficha tecnica", 20, 36, C_TEXTO, &FreeSansBold12pt7b);
  tft.drawFastHLine(20, 36, 170, C_ROJO);   // la línea roja ES la línea base

  // --- Tabla: etiqueta a la izquierda, valor a la derecha ---
  const char *etiquetas[3] = { "Microcontrolador", "Pantalla", "Resolucion" };
  const char *valores[3]   = { "ESP32",            "2.4 in",   "320 x 240" };
  for (int i = 0; i < 3; i++) {
    int base = 70 + i * 24;
    texto(etiquetas[i], 20, base, C_TENUE, &FreeSans9pt7b);
    textoDer(valores[i], W - 20, base, C_TEXTO, &FreeSans9pt7b);
  }
  tft.drawFastHLine(20, 128, W - 40, C_BORDE);

  // --- Etiqueta del valor grande ---
  texto("Temperatura simulada", VALOR_X, 146, C_TENUE, &FreeSans9pt7b);
}

// Dibuja el valor grande. Primero borra SOLO su zona -> sin parpadeo de toda la pantalla.
void dibujarValor(float temperatura) {
  char buf[16];
  snprintf(buf, sizeof(buf), "%.1f C", temperatura);   // 1 decimal

  // Color según el valor: verde (normal), naranja (tibio), rojo (caliente)
  uint16_t color = C_VERDE;
  if (temperatura > 28) color = C_NARANJA;
  if (temperatura > 32) color = C_ROJO;

  tft.fillRect(VALOR_X, VALOR_Y, VALOR_W, VALOR_H, C_FONDO);
  textoEnCaja(buf, VALOR_X, VALOR_Y, VALOR_W, VALOR_H, color, &FreeSansBold24pt7b);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  dibujarFicha();
}

void loop() {
  static unsigned long ultimo = 0;
  static float t = 0;
  if (millis() - ultimo >= 500) {
    ultimo = millis();
    t += 0.15;
    float temperatura = 27 + 6 * sin(t);   // oscila entre 21 y 33 °C
    dibujarValor(temperatura);
  }
}

/*
  EJERCICIOS
  1. Cambia FreeSansBold24pt7b por FreeSansBold18pt7b. ¿Cuántos píxeles mide
     ahora el texto? (Usa getTextBounds y Serial.printf para averiguarlo.)
  2. Agrega una cuarta fila a la tabla: "Memoria" / "4 MB".
  3. Crea una función textoIzqEnCaja() que alinee a la izquierda pero
     centrada verticalmente.
*/
