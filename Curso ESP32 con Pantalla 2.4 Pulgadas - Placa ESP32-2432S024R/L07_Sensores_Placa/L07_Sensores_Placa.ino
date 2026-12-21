/*
 ============================================================================
  LECCIÓN 7 - Sensores y actuadores de la propia placa
 ============================================================================
  Objetivo:
    Leer una entrada analógica (el sensor de luz), una entrada digital
    (el botón BOOT) y controlar dos salidas: la luz de fondo con PWM y la
    bocina con tonos.

  Qué hace:
    - Lee el sensor de luz (LDR) en el GPIO34 y lo muestra como % y barra.
    - Modo AUTO: el brillo de la pantalla sigue a la luz del ambiente.
      La barra de brillo (verde) solo muestra lo que eligió el sensor.
    - Modo MANUAL: la barra de brillo (azul) se vuelve un deslizador:
      arrástrala con el lápiz para elegir el brillo.
    - El LED RGB indica el nivel de luz (rojo = oscuro, verde = mucha luz).
    - Cambiar de modo: botón BOOT o tocar la etiqueta "AUTO / MANUAL".
    - Tocar la tarjeta de luz reinicia el auto-rango (mínimo y máximo).

  Conceptos:
    - ADC (convertidor analógico-digital): analogRead() da 0 a 4095 (12 bits).
    - Ruido y filtro de promedio móvil exponencial (EMA).
    - Auto-rango: guardar el mínimo y máximo vistos para obtener un %.
    - PWM: "encender y apagar muy rápido" para simular niveles intermedios.
    - Estados de una interfaz: el mismo control se ve y se comporta
      distinto según el modo (solo indicador vs. deslizador).
    - Tonos con LEDC en la bocina (GPIO26), conector SPK.

  CÓMO COMPROBAR EL SENSOR DE LUZ:
    1. Toca la tarjeta "Luz ambiente" para reiniciar el rango.
    2. Tapa el sensor con el dedo unos segundos: el % debe BAJAR.
    3. Ilumínalo con una lámpara o la linterna del celular: el % debe SUBIR.
    Si en tu placa ocurre al revés, cambia MAS_LUZ_MENOR_VALOR a false.
    El sensor está junto al LED RGB, del lado derecho de la pantalla.

  Archivos: L07_Sensores_Placa.ino + placa.h
 ============================================================================
*/
#include "placa.h"

#define MAS_LUZ_MENOR_VALOR true   // ver "cómo comprobar el sensor"
const int BRILLO_MINIMO = 40;      // en automático nunca baja de aquí

// ---------------------------------------------------------------------------
// Bocina: tono con LEDC (compatible con núcleo ESP32 2.x y 3.x)
// ---------------------------------------------------------------------------
void iniciarBocina() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BOCINA, 2000, 8);
#else
  ledcSetup(2, 2000, 8);            // canal 2 (el 0 lo usa la luz de fondo)
  ledcAttachPin(PIN_BOCINA, 2);
#endif
}

void bip(int frecuencia, int duracionMs) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BOCINA, frecuencia);
  delay(duracionMs);
  ledcWriteTone(PIN_BOCINA, 0);
#else
  ledcWriteTone(2, frecuencia);
  delay(duracionMs);
  ledcWriteTone(2, 0);
#endif
}

// ---------------------------------------------------------------------------
// Sensor de luz con filtro y auto-rango
// ---------------------------------------------------------------------------
float ldrFiltrado = -1;          // valor suavizado
int ldrMin = 4095, ldrMax = 0;   // extremos vistos (auto-rango)

void reiniciarRango() {
  ldrMin = 4095;
  ldrMax = 0;
}

int leerLuzPorcentaje() {
  int crudo = analogRead(PIN_LDR);                  // 0..4095
  if (ldrFiltrado < 0) ldrFiltrado = crudo;
  ldrFiltrado = 0.85 * ldrFiltrado + 0.15 * crudo;  // EMA: 85 % lo anterior + 15 % lo nuevo

  int v = (int)ldrFiltrado;
  ldrMin = min(ldrMin, v);
  ldrMax = max(ldrMax, v);
  if (ldrMax - ldrMin < 20) return 50;              // aún no hay rango suficiente

  int pct = map(v, ldrMin, ldrMax, 0, 100);
  if (MAS_LUZ_MENOR_VALOR) pct = 100 - pct;
  return constrain(pct, 0, 100);
}

// ---------------------------------------------------------------------------
// Geometría de la interfaz
// ---------------------------------------------------------------------------
// Tarjeta de luz
const int LUZ_X = 12, LUZ_Y = 44, LUZ_W = W - 24, LUZ_H = 104;
// Tarjeta de brillo
const int BRI_X = 12, BRI_Y = 156, BRI_W = W - 24, BRI_H = 76;
// Etiqueta de modo (también es un botón)
const int MODO_X = BRI_X + BRI_W - 104, MODO_Y = BRI_Y + 8, MODO_W = 92, MODO_H = 26;
// Deslizador de brillo
const int SL_X = BRI_X + 24, SL_W = BRI_W - 48 - 52, SL_CY = BRI_Y + 54;

bool brilloAuto = true;
int brillo = 255;

// ---------------------------------------------------------------------------
// Dibujo
// ---------------------------------------------------------------------------
void dibujarFijo() {
  tft.fillScreen(C_FONDO);
  texto("Sensores de la placa", 16, 30, C_TEXTO, &FreeSansBold12pt7b);
  tft.fillRoundRect(LUZ_X, LUZ_Y, LUZ_W, LUZ_H, 10, C_SUP);
  texto("Luz ambiente", LUZ_X + 14, LUZ_Y + 24, C_TENUE, &FreeSans9pt7b);
  tft.fillRoundRect(BRI_X, BRI_Y, BRI_W, BRI_H, 10, C_SUP);
  texto("Brillo", BRI_X + 14, BRI_Y + 26, C_TENUE, &FreeSans9pt7b);
}

void dibujarLuz(int pct) {
  char buf[48];
  snprintf(buf, sizeof(buf), "%d %%", pct);
  tft.fillRect(LUZ_X + 170, LUZ_Y + 6, LUZ_W - 176, 28, C_SUP);
  textoDer(buf, LUZ_X + LUZ_W - 14, LUZ_Y + 26, C_TEXTO, &FreeSansBold12pt7b);

  // Barra de luz
  int bw = LUZ_W - 28, lleno = map(pct, 0, 100, 0, bw);
  tft.fillRoundRect(LUZ_X + 14, LUZ_Y + 42, lleno, 16, 6, C_NARANJA);
  tft.fillRoundRect(LUZ_X + 14 + lleno, LUZ_Y + 42, bw - lleno, 16, 6, C_SUP2);

  // Lectura cruda (para la explicación del ADC) e indicación de uso
  tft.fillRect(LUZ_X + 14, LUZ_Y + 66, LUZ_W - 28, 34, C_SUP);
  tft.setFont(NULL);
  tft.setTextSize(1);
  tft.setTextColor(C_TENUE);
  snprintf(buf, sizeof(buf), "ADC: %4d  (min %d, max %d)", (int)ldrFiltrado, ldrMin, ldrMax);
  tft.setCursor(LUZ_X + 14, LUZ_Y + 70);
  tft.print(buf);
  tft.setCursor(LUZ_X + 14, LUZ_Y + 84);
  tft.print("Tapalo: el % baja. Toca aqui: reiniciar");
}

// Etiqueta de modo: verde "AUTO" o azul "MANUAL"
void dibujarModo() {
  tft.fillRoundRect(MODO_X, MODO_Y, MODO_W, MODO_H, MODO_H / 2, brilloAuto ? C_VERDE : C_ACENTO);
  textoEnCaja(brilloAuto ? "AUTO" : "MANUAL", MODO_X, MODO_Y, MODO_W, MODO_H, C_FONDO, &FreeSansBold9pt7b);
}

// Barra de brillo: indicador en AUTO, deslizador con perilla en MANUAL
void dibujarBarraBrillo() {
  uint16_t color = brilloAuto ? C_VERDE : C_ACENTO;
  int w = map(brillo, 0, 255, 0, SL_W);

  tft.fillRect(SL_X - 13, SL_CY - 13, SL_W + 26, 27, C_SUP);          // borrar la zona
  tft.fillRoundRect(SL_X, SL_CY - 4, SL_W, 8, 4, C_BORDE);              // riel
  tft.fillRoundRect(SL_X, SL_CY - 4, max(w, 8), 8, 4, color);           // parte llena
  if (!brilloAuto) {                                                    // perilla solo en manual
    tft.fillCircle(SL_X + w, SL_CY, 11, C_TEXTO);
    tft.fillCircle(SL_X + w, SL_CY, 4, color);
  }

  char buf[8];
  snprintf(buf, sizeof(buf), "%d%%", brillo * 100 / 255);
  tft.fillRect(SL_X + SL_W + 16, SL_CY - 10, BRI_X + BRI_W - (SL_X + SL_W + 16) - 8, 22, C_SUP);
  textoDer(buf, BRI_X + BRI_W - 14, SL_CY + 6, C_TEXTO, &FreeSansBold9pt7b);
}

void cambiarModo() {
  brilloAuto = !brilloAuto;
  bip(brilloAuto ? 1600 : 900, 60);
  dibujarModo();
  dibujarBarraBrillo();
}

void fijarBrilloManual(int x) {
  x = constrain(x, SL_X, SL_X + SL_W);
  brillo = map(x, SL_X, SL_X + SL_W, 10, 255);   // nunca totalmente apagada
  fijarBrillo(brillo);
  dibujarBarraBrillo();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  iniciarPantalla();
  iniciarLedRGB();
  iniciarBocina();
  iniciarTactil();
  calibrarSiHaceFalta();          // el deslizador necesita el táctil calibrado
  dibujarFijo();
  dibujarModo();
  dibujarBarraBrillo();
  bip(1200, 80);
}

void loop() {
  static unsigned long tLectura = 0;

  // --- BOOT: alternar modo (detección de flanco) ---
  static bool bootAntes = HIGH;
  bool boot = digitalRead(PIN_BOOT);
  if (bootAntes == HIGH && boot == LOW) cambiarModo();
  bootAntes = boot;

  // --- Táctil ---
  static bool tocabaAntes = false;
  int x, y;
  bool tocando = leerToque(x, y);
  if (tocando) {
    bool nuevo = !tocabaAntes;                                  // flanco: toque nuevo
    if (nuevo && x >= MODO_X && x < MODO_X + MODO_W && y >= MODO_Y && y < MODO_Y + MODO_H + 6) {
      cambiarModo();                                            // tocar la etiqueta
    } else if (nuevo && y >= LUZ_Y && y < LUZ_Y + LUZ_H) {
      reiniciarRango();                                         // tocar la tarjeta de luz
      bip(2000, 30);
    } else if (!brilloAuto && y > SL_CY - 22 && y < SL_CY + 22) {
      fijarBrilloManual(x);                                     // arrastrar el deslizador
    }
  }
  tocabaAntes = tocando;

  // --- Lectura y actualización cada 100 ms ---
  if (millis() - tLectura >= 100) {
    tLectura = millis();
    int luz = leerLuzPorcentaje();

    if (brilloAuto) {
      int nuevo = map(luz, 0, 100, BRILLO_MINIMO, 255);
      if (abs(nuevo - brillo) >= 3) {          // evita redibujar por cambios mínimos
        brillo = nuevo;
        fijarBrillo(brillo);
        dibujarBarraBrillo();
      }
    }

    // Semáforo en el LED RGB
    if (luz < 30)      ledRGB(true, false, false);   // rojo
    else if (luz < 70) ledRGB(true, true, false);    // amarillo
    else               ledRGB(false, true, false);   // verde

    dibujarLuz(luz);
  }
  delay(5);
}

/*
  EJERCICIOS
  1. Cambia el 0.15 del filtro por 0.5 y por 0.02. ¿Qué pasa con la rapidez y el ruido?
  2. Guarda el modo y el brillo manual en Preferences para que no se pierdan.
  3. Agrega una alarma: si la luz baja de 10 %, suena un bip cada 2 segundos.
*/
