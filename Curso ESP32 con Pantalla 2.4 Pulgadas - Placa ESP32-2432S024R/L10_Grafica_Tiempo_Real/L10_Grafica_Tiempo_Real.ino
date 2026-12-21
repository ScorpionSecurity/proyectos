/*
 ============================================================================
  LECCIÓN 10 - Gráfica en tiempo real
 ============================================================================
  Objetivo:
    Guardar un historial de lecturas y dibujarlo como una gráfica que se
    desplaza, con ejes, cuadrícula y estadísticas (mínimo, máximo, promedio).

  Qué hace:
    Grafica dos señales al mismo tiempo:
      - Naranja: sensor de luz de la placa (GPIO34)
      - Azul:    entrada analógica IO35 (el potenciómetro de la lección 9)
    Toca la gráfica para pausarla y vuelve a tocar para continuar.

  Conceptos:
    - Búfer circular: un arreglo de tamaño fijo donde el dato más nuevo
      reemplaza al más viejo (sin mover todos los elementos).
    - Escalar datos a píxeles: map() del rango del sensor a la altura.
    - Lienzo en memoria (lección 4) para que la gráfica no parpadee.
    - Muestreo: tomamos 10 lecturas por segundo (cada 100 ms).

  Archivos: L10_Grafica_Tiempo_Real.ino + placa.h
 ============================================================================
*/
#include "placa.h"

// Área de la gráfica
const int GX = 8, GY = 40, GW = 280, GH = 150;
GFXcanvas16 grafica(GW, GH);           // 280 x 150 x 2 bytes = 84 000 bytes de RAM

// Búfer circular: un dato por cada columna de píxeles
const int N = GW;
uint16_t datosLuz[N], datosAnalog[N];  // valores de 0 a 4095
int indice = 0;                        // dónde se escribe el siguiente dato
int llenos = 0;                        // cuántos datos válidos hay
bool pausa = false;

void agregarDato(uint16_t luz, uint16_t analog) {
  datosLuz[indice] = luz;
  datosAnalog[indice] = analog;
  indice = (indice + 1) % N;           // al llegar al final, vuelve a 0
  if (llenos < N) llenos++;
}

// Lee el dato i-ésimo en orden cronológico (0 = el más viejo)
uint16_t dato(const uint16_t *serie, int i) {
  int inicio = (indice - llenos + N) % N;
  return serie[(inicio + i) % N];
}

// Convierte un valor 0..4095 a una fila del lienzo (0 arriba)
int filaDe(uint16_t v) {
  return map(v, 0, 4095, GH - 2, 1);
}

void dibujarSerie(const uint16_t *serie, uint16_t color) {
  int x0 = GW - llenos;                // la serie llega pegada a la derecha
  for (int i = 1; i < llenos; i++) {
    grafica.drawLine(x0 + i - 1, filaDe(dato(serie, i - 1)), x0 + i, filaDe(dato(serie, i)), color);
  }
}

void dibujarGrafica() {
  grafica.fillScreen(C_SUP);
  for (int k = 1; k < 4; k++)                                  // cuadrícula horizontal
    grafica.drawFastHLine(0, GH * k / 4, GW, C_BORDE);
  for (int x = GW - 1; x > 0; x -= 50)                         // una línea cada 5 s
    grafica.drawFastVLine(x, 0, GH, C_SUP2);
  dibujarSerie(datosLuz, C_NARANJA);
  dibujarSerie(datosAnalog, C_ACENTO);
  if (pausa) {
    grafica.fillRoundRect(GW / 2 - 40, 8, 80, 22, 6, C_TEXTO);
    grafica.setFont(NULL);
    grafica.setTextColor(C_FONDO);
    grafica.setCursor(GW / 2 - 15, 15);
    grafica.print("PAUSA");
  }
  tft.drawRGBBitmap(GX, GY, grafica.getBuffer(), GW, GH);
}

// Estadísticas de una serie
void estadisticas(const uint16_t *serie, int &mn, int &mx, int &prom) {
  long suma = 0;
  mn = 4095; mx = 0;
  for (int i = 0; i < llenos; i++) {
    int v = dato(serie, i);
    mn = min(mn, v); mx = max(mx, v); suma += v;
  }
  prom = llenos ? suma / llenos : 0;
}

void dibujarEstadisticas() {
  int mn, mx, pr;
  char buf[48];
  tft.fillRect(0, GY + GH + 4, W, H - GY - GH - 4, C_FONDO);

  estadisticas(datosLuz, mn, mx, pr);
  snprintf(buf, sizeof(buf), "Luz    min %4d  max %4d  prom %4d", mn, mx, pr);
  tft.setFont(NULL);
  tft.setTextColor(C_NARANJA);
  tft.setCursor(GX, GY + GH + 10);
  tft.print(buf);

  estadisticas(datosAnalog, mn, mx, pr);
  snprintf(buf, sizeof(buf), "IO35   min %4d  max %4d  prom %4d", mn, mx, pr);
  tft.setTextColor(C_ACENTO);
  tft.setCursor(GX, GY + GH + 26);
  tft.print(buf);
}

void dibujarEjes() {
  tft.fillScreen(C_FONDO);
  texto("Grafica en tiempo real", 8, 26, C_TEXTO, &FreeSansBold12pt7b);
  tft.setFont(NULL);
  tft.setTextColor(C_TENUE);
  tft.setCursor(GX + GW + 4, GY);          tft.print("4095");
  tft.setCursor(GX + GW + 4, GY + GH - 8); tft.print("0");
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarTactil();
  calibrarSiHaceFalta();
  pinMode(PIN_SENSOR_ANALOG, INPUT);
  dibujarEjes();
}

void loop() {
  static unsigned long tMuestra = 0;

  int x, y;
  if (leerToque(x, y)) {                     // tocar = pausar / continuar
    pausa = !pausa;
    dibujarGrafica();
    esperarSoltar();
  }

  if (!pausa && millis() - tMuestra >= 100) {
    tMuestra = millis();
    agregarDato(analogRead(PIN_LDR), analogRead(PIN_SENSOR_ANALOG));
    dibujarGrafica();
    if (indice % 10 == 0) dibujarEstadisticas();   // una vez por segundo
  }
}

/*
  EJERCICIOS
  1. Cambia el muestreo a 500 ms. ¿Cuántos segundos de historia caben ahora?
  2. Agrega un botón para elegir qué serie mostrar (luz, IO35 o ambas).
  3. Grafica la temperatura del DHT22 (lección 8) con su propia escala.
*/
