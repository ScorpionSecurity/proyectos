/*
 ============================================================================
  LECCIÓN 5 - El táctil: lecturas crudas, calibración y una app de dibujo
 ============================================================================
  Objetivo:
    Entender cómo funciona un táctil resistivo, por qué hay que calibrarlo
    y usarlo para dibujar con el lápiz.

  Cómo funciona un táctil resistivo:
    Son dos láminas con una capa resistiva. Al presionar se tocan y el chip
    XPT2046 mide voltajes que dan una posición "cruda" de 0 a 4095 en cada
    eje. Esos números NO son píxeles: dependen de cada panel. Por eso se
    calibra: se tocan 3 puntos cuya posición en píxeles conocemos y con una
    regla de tres se convierte cualquier lectura cruda a píxeles.

  Qué hace:
    1. Si no hay calibración guardada, la pide (3 cruces).
    2. Abre una app de dibujo: paleta de colores arriba, botón "Borrar" y
       lectura de coordenadas crudas y en píxeles.
    El botón BOOT (1 s) repite la calibración.

  Conceptos:
    - Lectura cruda vs. lectura calibrada (leerCrudo / leerToque en placa.h).
    - Promediar lecturas para reducir ruido.
    - Detectar en qué rectángulo cae un toque ("hit test").
    - La calibración se guarda y la usan las lecciones siguientes.

  Archivos: L05_Tactil.ino + placa.h
 ============================================================================
*/
#include "placa.h"

// Paleta de colores (barra superior)
const uint16_t PALETA[6] = { C_TEXTO, C_ROJO, C_VERDE, C_ACENTO, C_NARANJA, C_MORADO };
const int CASILLA = 36;                  // tamaño de cada cuadro de color
const int BARRA_H = 44;                  // alto de la barra superior
const int BORRAR_X = 230;                // botón "Borrar"

uint16_t colorPincel = C_TEXTO;
int grosor = 3;

void dibujarBarraHerramientas() {
  tft.fillRect(0, 0, W, BARRA_H, C_BARRA);
  for (int i = 0; i < 6; i++) {
    int x = 6 + i * CASILLA;
    tft.fillRoundRect(x, 6, CASILLA - 6, CASILLA - 6, 6, PALETA[i]);
    if (PALETA[i] == colorPincel)                       // marca el color activo
      tft.drawRoundRect(x - 2, 4, CASILLA - 2, CASILLA - 2, 8, C_TEXTO);
  }
  tft.fillRoundRect(BORRAR_X, 6, W - BORRAR_X - 6, 32, 8, C_SUP2);
  textoEnCaja("Borrar", BORRAR_X, 6, W - BORRAR_X - 6, 32, C_TEXTO, &FreeSansBold9pt7b);
}

void limpiarLienzo() {
  tft.fillRect(0, BARRA_H, W, H - BARRA_H, C_FONDO);
}

// Muestra abajo las coordenadas: útil para explicar crudo vs. píxeles
void mostrarCoordenadas(int rx, int ry, int x, int y) {
  char buf[48];
  snprintf(buf, sizeof(buf), "crudo %4d,%4d  ->  px %3d,%3d", rx, ry, x, y);
  tft.fillRect(0, H - 16, W, 16, C_BARRA);
  tft.setFont(NULL);
  tft.setTextColor(C_TENUE);
  tft.setCursor(6, H - 12);
  tft.print(buf);
}

void iniciarApp() {
  tft.fillScreen(C_FONDO);
  dibujarBarraHerramientas();
  limpiarLienzo();
  mostrarCoordenadas(0, 0, 0, 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  iniciarPantalla();
  iniciarTactil();          // placa.h, sección 6
  calibrarSiHaceFalta();
  iniciarApp();
}

void loop() {
  static int xAnt = -1, yAnt = -1;         // punto anterior, para unir con líneas

  int x, y, rx, ry;
  if (leerCrudo(rx, ry) && leerToque(x, y)) {
    mostrarCoordenadas(rx, ry, x, y);

    if (y < BARRA_H) {                      // --- toque en la barra superior ---
      if (x >= BORRAR_X) {
        limpiarLienzo();
      } else {
        int i = (x - 6) / CASILLA;          // ¿qué casilla se tocó?
        if (i >= 0 && i < 6) {
          colorPincel = PALETA[i];
          dibujarBarraHerramientas();
        }
      }
      esperarSoltar();
      xAnt = -1;
    } else if (y < H - 16) {                // --- dibujar en el lienzo ---
      if (xAnt >= 0) {
        // Línea gruesa: varias líneas desplazadas
        for (int d = -grosor / 2; d <= grosor / 2; d++) {
          tft.drawLine(xAnt + d, yAnt, x + d, y, colorPincel);
          tft.drawLine(xAnt, yAnt + d, x, y + d, colorPincel);
        }
      } else {
        tft.fillCircle(x, y, grosor / 2 + 1, colorPincel);
      }
      xAnt = x;
      yAnt = y;
    }
  } else {
    xAnt = -1;                              // se levantó el lápiz
  }

  // BOOT presionado 1 segundo = volver a calibrar
  if (digitalRead(PIN_BOOT) == LOW) {
    delay(1000);
    if (digitalRead(PIN_BOOT) == LOW) {
      calibrar();
      iniciarApp();
    }
  }
  delay(5);
}

/*
  EJERCICIOS
  1. Agrega dos botones "+" y "-" para cambiar el grosor del pincel.
  2. Dibuja con el dedo y luego con el lápiz. ¿Cuál es más preciso y por qué?
  3. Toca las 4 esquinas y anota las lecturas crudas. ¿Los ejes están
     invertidos o cruzados en tu placa?
*/
