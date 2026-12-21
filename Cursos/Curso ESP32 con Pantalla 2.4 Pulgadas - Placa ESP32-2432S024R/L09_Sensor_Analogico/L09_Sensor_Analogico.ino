/*
 ============================================================================
  LECCIÓN 9 - Sensor analógico externo, indicador de aguja y alarma
 ============================================================================
  Objetivo:
    Leer un voltaje analógico en IO35, convertirlo a unidades útiles,
    mostrarlo en un indicador circular y disparar una alarma con umbral
    ajustable desde la pantalla.

  Conexión de práctica (potenciómetro de 10 kohm):
      Pata 1  -> GND   (conector CN1)
      Centro  -> IO35  (conector P3)
      Pata 3  -> 3.3V  (conector CN1)

  ¡IMPORTANTE! El ESP32 soporta como máximo 3.3 V en sus entradas.
    Muchos sensores analógicos (por ejemplo los de gas MQ-x) funcionan a
    5 V y su salida puede llegar a 5 V. Para ellos usa un divisor de
    voltaje (por ejemplo 10 kohm + 20 kohm) y ajusta FACTOR_DIVISOR.

  Qué hace:
    - Indicador de aguja (0 a 100 %) con zona de alarma marcada.
    - Botones "-" y "+" para mover el umbral de alarma.
    - Al superar el umbral: LED rojo, aviso en pantalla y bip (si hay bocina).

  Conceptos:
    - analogReadMilliVolts(): voltaje ya corregido por el ESP32.
    - Filtro EMA para estabilizar la lectura.
    - Histéresis: la alarma se apaga 3 % por debajo del umbral para que
      no "tiemble" cuando el valor está justo en el límite.
    - Trigonometría para dibujar arcos y agujas (sin y cos).

  Archivos: L09_Sensor_Analogico.ino + placa.h
 ============================================================================
*/
#include "placa.h"

const float FACTOR_DIVISOR = 1.0;     // 1.0 sin divisor; 1.5 con 10k+20k
const int   MV_MAXIMO = 3300;         // milivoltios que equivalen a 100 %

// Geometría del indicador
const int GX = 110, GY = 150, GR = 86;          // centro y radio
const float ANG_INI = PI * 0.75, ANG_FIN = PI * 2.25;   // arco de 270°

float valorFiltrado = 0;
int umbral = 70;                       // % para disparar la alarma
bool alarma = false;

// --- Botones simples (ver lección 6) ---
struct Boton { int16_t x, y, w, h; const char *texto; };
Boton bMenos = { 222, 168, 40, 44, "-" };
Boton bMas   = { 270, 168, 40, 44, "+" };

bool dentro(const Boton &b, int x, int y) {
  return x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h;
}

void dibujarBotonSimple(const Boton &b) {
  tft.fillRoundRect(b.x, b.y, b.w, b.h, 8, C_SUP2);
  textoEnCaja(b.texto, b.x, b.y, b.w, b.h, C_TEXTO, &FreeSansBold12pt7b);
}

// Ángulo correspondiente a un porcentaje
float anguloDe(float pct) {
  return ANG_INI + (ANG_FIN - ANG_INI) * pct / 100.0;
}

// Arco grueso: muchos segmentos cortos de línea
void arco(float pctDesde, float pctHasta, int grosor, uint16_t color) {
  for (float p = pctDesde; p <= pctHasta; p += 0.5) {
    float a = anguloDe(p);
    for (int g = 0; g < grosor; g++) {
      tft.drawPixel(GX + cos(a) * (GR - g), GY + sin(a) * (GR - g), color);
    }
  }
}

void dibujarEscala() {
  tft.fillRect(0, 36, 214, H - 36, C_FONDO);
  arco(0, umbral, 10, C_SUP2);          // zona normal
  arco(umbral, 100, 10, C_ROJO);        // zona de alarma
}

void dibujarAguja(float pct, uint16_t color) {
  float a = anguloDe(pct);
  int x = GX + cos(a) * (GR - 16), y = GY + sin(a) * (GR - 16);
  tft.drawLine(GX, GY, x, y, color);
  tft.drawLine(GX + 1, GY, x + 1, y, color);
  tft.fillCircle(GX, GY, 6, color);
}

void dibujarValor(float pct, int mv) {
  char buf[16];
  snprintf(buf, sizeof(buf), "%.0f%%", pct);
  tft.fillRect(GX - 50, GY + 14, 100, 34, C_FONDO);
  textoEnCaja(buf, GX - 50, GY + 14, 100, 34, alarma ? C_ROJO : C_TEXTO, &FreeSansBold18pt7b);
  snprintf(buf, sizeof(buf), "%d mV", mv);
  tft.fillRect(GX - 50, GY + 50, 100, 20, C_FONDO);
  textoEnCaja(buf, GX - 50, GY + 50, 100, 20, C_TENUE, &FreeSans9pt7b);
}

void dibujarPanelDerecho() {
  tft.fillRect(214, 36, W - 214, H - 36, C_FONDO);
  texto("Umbral", 222, 70, C_TENUE, &FreeSans9pt7b);
  char buf[8];
  snprintf(buf, sizeof(buf), "%d%%", umbral);
  texto(buf, 222, 108, C_TEXTO, &FreeSansBold18pt7b);
  if (alarma) {
    tft.fillRoundRect(222, 122, 88, 32, 8, C_ROJO);
    textoEnCaja("ALARMA", 222, 122, 88, 32, C_TEXTO, &FreeSansBold9pt7b);
  }
  dibujarBotonSimple(bMenos);
  dibujarBotonSimple(bMas);
}

void bip() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BOCINA, 2000); delay(40); ledcWriteTone(PIN_BOCINA, 0);
#else
  ledcWriteTone(2, 2000); delay(40); ledcWriteTone(2, 0);
#endif
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarLedRGB();
  iniciarTactil();
  calibrarSiHaceFalta();
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BOCINA, 2000, 8);
#else
  ledcSetup(2, 2000, 8);
  ledcAttachPin(PIN_BOCINA, 2);
#endif
  pinMode(PIN_SENSOR_ANALOG, INPUT);

  tft.fillScreen(C_FONDO);
  texto("Sensor analogico (IO35)", 12, 28, C_TEXTO, &FreeSansBold12pt7b);
  dibujarEscala();
  dibujarPanelDerecho();
}

void loop() {
  static unsigned long tLectura = 0, tBip = 0;
  static float pctAnterior = -1;

  // --- Táctil: ajustar umbral ---
  int x, y;
  if (leerToque(x, y)) {
    if (dentro(bMenos, x, y)) umbral = max(5, umbral - 5);
    if (dentro(bMas, x, y))   umbral = min(95, umbral + 5);
    if (dentro(bMenos, x, y) || dentro(bMas, x, y)) {
      dibujarEscala();
      dibujarPanelDerecho();
      pctAnterior = -1;                // forzar redibujo de la aguja
      esperarSoltar();
    }
  }

  // --- Lectura cada 50 ms ---
  if (millis() - tLectura >= 50) {
    tLectura = millis();
    int mv = analogReadMilliVolts(PIN_SENSOR_ANALOG) * FACTOR_DIVISOR;
    valorFiltrado = 0.8 * valorFiltrado + 0.2 * mv;
    float pct = constrain(valorFiltrado * 100.0 / MV_MAXIMO, 0, 100);

    // Alarma con histéresis
    bool antes = alarma;
    if (pct >= umbral) alarma = true;
    if (pct < umbral - 3) alarma = false;
    if (alarma != antes) dibujarPanelDerecho();
    ledRGB(alarma, !alarma, false);    // rojo en alarma, verde normal

    // Redibujar solo si cambió al menos medio punto
    if (fabs(pct - pctAnterior) >= 0.5) {
      if (pctAnterior >= 0) dibujarAguja(pctAnterior, C_FONDO);   // borrar la anterior
      dibujarAguja(pct, alarma ? C_ROJO : C_ACENTO);
      dibujarValor(pct, (int)valorFiltrado);
      pctAnterior = pct;
    }
  }

  // --- Bip de alarma cada segundo ---
  if (alarma && millis() - tBip > 1000) {
    tBip = millis();
    bip();
  }
}

/*
  EJERCICIOS
  1. Convierte el voltaje a otra unidad (por ejemplo, 0-3300 mV -> 0-50 C).
  2. Agrega marcas cada 10 % en la escala del indicador.
  3. Guarda el umbral en Preferences para que no se pierda al apagar.
*/
