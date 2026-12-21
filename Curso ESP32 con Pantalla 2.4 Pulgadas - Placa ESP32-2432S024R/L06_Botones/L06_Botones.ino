/*
 ============================================================================
  LECCIÓN 6 - Botones táctiles profesionales
 ============================================================================
  Objetivo:
    Crear botones reutilizables con una estructura (struct), detectar
    "presionar / mantener / soltar" y controlar hardware real con ellos.

  Qué hace:
    - Tres interruptores que encienden el rojo, el verde y el azul del LED RGB.
    - Un contador con botones "-" y "+" que se repiten al mantenerlos.
    - Cada botón cambia de color mientras está presionado.

  Conceptos:
    - struct Boton: agrupar posición, tamaño, texto y color en un solo tipo.
    - Arreglos de botones: un solo for para dibujar y detectar todos.
    - Máquina de estados del toque: presionar (flanco), mantener, soltar.
    - Anti-rebote del táctil: considerar "suelto" solo tras 70 ms sin toque.
    - Repetición al mantener: primera repetición a los 450 ms, luego cada 80 ms.

  Archivos: L06_Botones.ino + placa.h
 ============================================================================
*/
#include "placa.h"

// ---------------------------------------------------------------------------
// Definición del botón
// ---------------------------------------------------------------------------
struct Boton {
  int16_t x, y, w, h;      // rectángulo
  const char *texto;       // etiqueta
  uint16_t color;          // color normal
  bool repetir;            // ¿se repite al mantenerlo?
  bool activo;             // para interruptores: encendido / apagado
};

// Índices para no usar "números mágicos"
enum { B_ROJO, B_VERDE, B_AZUL, B_MENOS, B_MAS, N_BOTONES };

Boton botones[N_BOTONES] = {
  {  16,  50, 88, 56, "Rojo",  C_ROJO,   false, false },
  { 116,  50, 88, 56, "Verde", C_VERDE,  false, false },
  { 216,  50, 88, 56, "Azul",  C_ACENTO, false, false },
  {  16, 166, 88, 60, "-",     C_SUP2,   true,  false },
  { 216, 166, 88, 60, "+",     C_SUP2,   true,  false },
};

int contador = 0;

// ---------------------------------------------------------------------------
// Dibujo
// ---------------------------------------------------------------------------
void dibujarBoton(int i, bool presionado) {
  const Boton &b = botones[i];
  // Interruptor apagado = gris; encendido = su color; presionado = blanco
  uint16_t fondo = b.color;
  if (i <= B_AZUL && !b.activo) fondo = C_SUP2;
  if (presionado) fondo = C_TEXTO;
  uint16_t letra = presionado ? C_FONDO : C_TEXTO;

  tft.fillRoundRect(b.x, b.y, b.w, b.h, 10, fondo);
  tft.drawRoundRect(b.x, b.y, b.w, b.h, 10, C_BORDE);
  // Los signos de una sola letra (- y +) se ven mejor con una fuente grande
  const GFXfont *fuente = strlen(b.texto) == 1 ? &FreeSansBold24pt7b : &FreeSansBold12pt7b;
  textoEnCaja(b.texto, b.x, b.y, b.w, b.h, letra, fuente);
}

void dibujarContador() {
  char buf[12];
  snprintf(buf, sizeof(buf), "%d", contador);
  tft.fillRect(110, 166, 100, 60, C_FONDO);
  textoEnCaja(buf, 110, 166, 100, 60, C_TEXTO, &FreeSansBold24pt7b);
}

void dibujarTodo() {
  tft.fillScreen(C_FONDO);
  texto("LED RGB", 16, 38, C_TENUE, &FreeSans9pt7b);
  texto("Contador", 16, 154, C_TENUE, &FreeSans9pt7b);
  for (int i = 0; i < N_BOTONES; i++) dibujarBoton(i, false);
  dibujarContador();
}

// ---------------------------------------------------------------------------
// Lógica
// ---------------------------------------------------------------------------
// Devuelve el índice del botón en (x, y), o -1 si no hay ninguno
int botonEn(int x, int y) {
  for (int i = 0; i < N_BOTONES; i++) {
    const Boton &b = botones[i];
    if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h) return i;
  }
  return -1;
}

// Qué hace cada botón
void accion(int i) {
  switch (i) {
    case B_ROJO:
    case B_VERDE:
    case B_AZUL:
      botones[i].activo = !botones[i].activo;     // alternar
      ledRGB(botones[B_ROJO].activo, botones[B_VERDE].activo, botones[B_AZUL].activo);
      break;
    case B_MENOS: contador--; dibujarContador(); break;
    case B_MAS:   contador++; dibujarContador(); break;
  }
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarLedRGB();
  iniciarTactil();
  calibrarSiHaceFalta();
  dibujarTodo();
}

void loop() {
  static bool antes = false;              // ¿había toque en la vuelta anterior?
  static int activo = -1;                 // botón que se está presionando
  static unsigned long ultimoToque = 0, tPresion = 0, tRepite = 0;
  static int tx = 0, ty = 0;

  int x, y;
  if (leerToque(x, y)) { ultimoToque = millis(); tx = x; ty = y; }
  bool tocando = ultimoToque != 0 && millis() - ultimoToque < 70;   // anti-rebote

  if (tocando && !antes) {                          // 1) PRESIONAR (flanco de subida)
    activo = botonEn(tx, ty);
    if (activo >= 0) {
      dibujarBoton(activo, true);
      accion(activo);
      tPresion = tRepite = millis();
    }
  } else if (tocando && antes) {                    // 2) MANTENER
    if (activo >= 0 && botones[activo].repetir &&
        millis() - tPresion > 450 && millis() - tRepite > 80) {
      tRepite = millis();
      accion(activo);
    }
  } else if (!tocando && antes) {                   // 3) SOLTAR (flanco de bajada)
    if (activo >= 0) dibujarBoton(activo, false);
    activo = -1;
  }
  antes = tocando;
  delay(10);
}

/*
  EJERCICIOS
  1. Agrega un botón "Reset" entre "-" y "+" (tendrás que mover el número).
  2. Haz que el contador no pase de 0 a 99 y cambie de color al llegar a 99.
  3. Cambia la acción para que ocurra al SOLTAR en lugar de al presionar.
     ¿Qué ventaja tiene eso si el usuario se arrepiente y desliza el dedo fuera?
*/
