/*
 ============================================================================
  LECCIÓN 11 - PROYECTO FINAL: Panel Pro con sensores
 ============================================================================
  Objetivo:
    Integrar todo el curso en una aplicación con interfaz profesional:
    navegación por pestañas, tarjetas con datos en vivo, gráfica, ajustes
    persistentes, calibración y brillo automático.

  Pantallas (barra lateral izquierda):
    Inicio    4 tarjetas: temperatura, humedad, luz e IO35. Tocar una
              tarjeta abre su gráfica.
    Sensores  Selector + gráfica de los últimos 3.6 minutos + mín/máx.
    Brillo    Deslizador, botones -/+ y modo "Auto" (usa el sensor de luz).
    Info      Datos del sistema y estado del sensor DHT22.
    Ajustes   Calibrar táctil, ajustar pantalla, girar 180°, mostrar
              toques y prueba de color.

  Hardware:
    - DHT22 en CN1 (3.3V, IO22, GND) - lección 8. Opcional: si no está,
      las tarjetas muestran "--".
    - Potenciómetro o sensor analógico en IO35 - lección 9. Opcional.

  Librerías: Adafruit ILI9341, Adafruit GFX, XPT2046_Touchscreen,
             DHT sensor library (+ Adafruit Unified Sensor).

  Botón BOOT: mantener 1 s = recalibrar táctil; 3 s = asistente de pantalla.

  Arquitectura (cómo está organizado el código):
    1. Tipos de datos   - pantallas, botones, sensores
    2. Retícula         - todas las medidas salen de unas pocas constantes
    3. Estado           - variables globales de la aplicación
    4. Sensores         - lectura, filtrado e historial
    5. Componentes      - íconos, barra de estado, navegación, botones
    6. Pantallas        - una función de dibujo por pantalla
    7. Acciones         - qué hace cada botón
    8. Eventos táctiles - presionar / mantener / soltar
    9. setup() y loop()

  Archivos: L11_Panel_Pro_Sensores.ino + placa.h
 ============================================================================
*/
#include "placa.h"
#include <DHT.h>

// ============================================================================
// 1. TIPOS DE DATOS (antes de cualquier función, por el preprocesador del IDE)
// ============================================================================
enum Pantalla { P_INICIO, P_SENSORES, P_BRILLO, P_INFO, P_AJUSTES, P_COLORES };

// Las 4 variables que medimos; el número sirve de índice en los arreglos
enum Sensor { S_TEMP, S_HUM, S_LUZ, S_ANALOG, N_SENSORES };

enum Estilo { E_BOTON, E_TARJETA, E_FILA, E_CHIP, E_INVISIBLE };

enum IdBoton {
  B_NADA = 0,
  B_T_TEMP, B_T_HUM, B_T_LUZ, B_T_ANALOG,            // tarjetas de inicio
  B_C_TEMP, B_C_HUM, B_C_LUZ, B_C_ANALOG,            // chips de "Sensores"
  B_BR_MENOS, B_BR_AUTO, B_BR_MAS,                   // brillo
  B_CAL, B_PANT, B_ROT, B_PUNTOS, B_COLOR,           // ajustes
  B_VOLVER_AJ,
  B_SLIDER = 50,
  B_NAV = 100                                        // 100..104 = pestañas
};

struct Boton {
  int16_t x, y, w, h;
  uint8_t id, estilo;
  const char *texto;
  uint16_t color;
  bool repetir;          // se repite al mantener presionado
};

// ============================================================================
// 2. RETÍCULA (todo se calcula a partir de estas constantes)
// ============================================================================
const int BAR_H = 30;                       // barra de estado superior
const int NAV_W = 64;                       // barra lateral
const int NAV_TABS = 5;
const int TAB_H = (H - BAR_H) / NAV_TABS;   // 42 px por pestaña
const int GAP = 10;                         // separación uniforme
const int CX = NAV_W + GAP;                 // área de contenido: x = 74
const int CY = BAR_H + GAP;                 //                    y = 40
const int CW = W - NAV_W - 2 * GAP;         //                    236 de ancho
const int CH = H - BAR_H - 2 * GAP;         //                    190 de alto
const int RADIO = 10;

const int TJ_W = (CW - GAP) / 2;            // tarjeta: 113
const int TJ_H = (CH - GAP) / 2;            // tarjeta: 90
const int BT_W = (CW - 2 * GAP) / 3;        // botón en fila de 3: 72
const int BT_H = 60;
const int BT_Y = CY + CH - BT_H;            // fila de botones abajo
const int PANEL_H = CH - BT_H - GAP;        // tarjeta superior: 120
const int FILA_H = CH / 5;                  // filas de ajustes / info: 38
const int CHIP_W = (CW - 3 * 6) / 4;        // chips del selector: 54
const int CHIP_H = 28;

// Gráfica de la pantalla "Sensores"
const int GR_X = CX + 10, GR_Y = CY + CHIP_H + 10 + 40, GR_W = CW - 20, GR_H = 100;
GFXcanvas16 lienzo(GR_W, GR_H);             // 216 x 100 píxeles en RAM

// Deslizador de brillo
const int SL_X = CX + 22, SL_W = CW - 44, SL_CY = CY + 98;

// ============================================================================
// 3. ESTADO
// ============================================================================
Pantalla pantalla = P_INICIO;
bool pantallaCambio = false;
int  brillo = 255;
bool brilloAuto = false;
bool mostrarToques = false;
Sensor sensorElegido = S_TEMP;

// ============================================================================
// 4. SENSORES: lectura, filtrado e historial
// ============================================================================
DHT dht(PIN_SENSOR_DIGITAL, DHT22);

const char *NOMBRE_SENSOR[N_SENSORES] = { "Temperatura", "Humedad", "Luz", "IO35" };
const char *CORTO_SENSOR[N_SENSORES]  = { "Temp", "Hum", "Luz", "IO35" };
const char *UNIDAD_SENSOR[N_SENSORES] = { "C", "%", "%", "%" };
const uint16_t COLOR_SENSOR[N_SENSORES] = { C_NARANJA, C_ACENTO, C_VERDE, C_MORADO };

float valor[N_SENSORES] = { NAN, NAN, NAN, NAN };   // última lectura (NAN = sin dato)
bool  dhtOk = false;

// Historial: un punto por segundo, 216 puntos = 3.6 minutos
const int HIST = GR_W;
float historial[N_SENSORES][HIST];
int   histIndice = 0, histLlenos = 0;

float ldrFiltrado = -1;
int   ldrMin = 4095, ldrMax = 0;
float analogFiltrado = -1;

#define MAS_LUZ_MENOR_VALOR true   // ver lección 7

void leerLuzYAnalog() {
  // Sensor de luz con filtro EMA y auto-rango (lección 7)
  int crudo = analogRead(PIN_LDR);
  ldrFiltrado = (ldrFiltrado < 0) ? crudo : 0.85 * ldrFiltrado + 0.15 * crudo;
  ldrMin = min(ldrMin, (int)ldrFiltrado);
  ldrMax = max(ldrMax, (int)ldrFiltrado);
  if (ldrMax - ldrMin >= 50) {
    int pct = map((int)ldrFiltrado, ldrMin, ldrMax, 0, 100);
    valor[S_LUZ] = constrain(MAS_LUZ_MENOR_VALOR ? 100 - pct : pct, 0, 100);
  }

  // Entrada analógica IO35 en % de 3.3 V (lección 9)
  int mv = analogReadMilliVolts(PIN_SENSOR_ANALOG);
  analogFiltrado = (analogFiltrado < 0) ? mv : 0.8 * analogFiltrado + 0.2 * mv;
  valor[S_ANALOG] = constrain(analogFiltrado * 100.0 / 3300, 0, 100);
}

void leerDHT() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  dhtOk = !(isnan(h) || isnan(t));
  valor[S_TEMP] = t;          // queda NAN si falló
  valor[S_HUM]  = h;
}

void guardarHistorial() {
  for (int s = 0; s < N_SENSORES; s++) historial[s][histIndice] = valor[s];
  histIndice = (histIndice + 1) % HIST;
  if (histLlenos < HIST) histLlenos++;
}

// i = 0 es el dato más viejo
float datoHist(int s, int i) {
  int inicio = (histIndice - histLlenos + HIST) % HIST;
  return historial[s][(inicio + i) % HIST];
}

// Texto del valor actual de un sensor ("23.4", "--")
void formatoValor(int s, char *buf, int n) {
  if (isnan(valor[s])) snprintf(buf, n, "--");
  else if (s == S_TEMP) snprintf(buf, n, "%.1f", valor[s]);
  else snprintf(buf, n, "%.0f", valor[s]);
}

// ============================================================================
// BOTONES DE CADA PANTALLA
// ============================================================================
Boton btnInicio[] = {
  { CX,              CY,               TJ_W, TJ_H, B_T_TEMP,   E_TARJETA, "Temp.",   C_NARANJA, false },
  { CX + TJ_W + GAP, CY,               TJ_W, TJ_H, B_T_HUM,    E_TARJETA, "Humedad", C_ACENTO,  false },
  { CX,              CY + TJ_H + GAP,  TJ_W, TJ_H, B_T_LUZ,    E_TARJETA, "Luz",     C_VERDE,   false },
  { CX + TJ_W + GAP, CY + TJ_H + GAP,  TJ_W, TJ_H, B_T_ANALOG, E_TARJETA, "IO35",    C_MORADO,  false },
};
Boton btnSensores[] = {
  { CX + 0 * (CHIP_W + 6), CY, CHIP_W, CHIP_H, B_C_TEMP,   E_CHIP, "Temp", C_NARANJA, false },
  { CX + 1 * (CHIP_W + 6), CY, CHIP_W, CHIP_H, B_C_HUM,    E_CHIP, "Hum",  C_ACENTO,  false },
  { CX + 2 * (CHIP_W + 6), CY, CHIP_W, CHIP_H, B_C_LUZ,    E_CHIP, "Luz",  C_VERDE,   false },
  { CX + 3 * (CHIP_W + 6), CY, CHIP_W, CHIP_H, B_C_ANALOG, E_CHIP, "IO35", C_MORADO,  false },
};
Boton btnBrillo[] = {
  { CX,                    BT_Y, BT_W, BT_H, B_BR_MENOS, E_BOTON, "-",    C_SUP2, true  },
  { CX + BT_W + GAP,       BT_Y, BT_W, BT_H, B_BR_AUTO,  E_BOTON, "Auto", C_SUP2, false },
  { CX + 2 * (BT_W + GAP), BT_Y, BT_W, BT_H, B_BR_MAS,   E_BOTON, "+",    C_SUP2, true  },
};
Boton btnAjustes[] = {
  { CX, CY + 0 * FILA_H, CW, FILA_H, B_CAL,    E_FILA, "Calibrar tactil",    0, false },
  { CX, CY + 1 * FILA_H, CW, FILA_H, B_PANT,   E_FILA, "Ajustar pantalla",   0, false },
  { CX, CY + 2 * FILA_H, CW, FILA_H, B_ROT,    E_FILA, "Girar pantalla 180", 0, false },
  { CX, CY + 3 * FILA_H, CW, FILA_H, B_PUNTOS, E_FILA, "Mostrar toques",     0, false },
  { CX, CY + 4 * FILA_H, CW, FILA_H, B_COLOR,  E_FILA, "Prueba de color",    0, false },
};
Boton btnColores[] = {
  { CX, CY, CW, CH, B_VOLVER_AJ, E_INVISIBLE, "", 0, false },
};

// ============================================================================
// 5. COMPONENTES DE LA INTERFAZ
// ============================================================================
// Íconos de la barra lateral, dibujados con figuras (lección 4)
void icono(int i, int cx, int cy, uint16_t c, uint16_t fondo) {
  switch (i) {
    case 0:  // casa
      tft.fillTriangle(cx - 11, cy - 1, cx, cy - 11, cx + 11, cy - 1, c);
      tft.fillRect(cx - 8, cy - 1, 16, 11, c);
      tft.fillRect(cx - 2, cy + 3, 5, 7, fondo);
      break;
    case 1:  // gráfica
      tft.drawFastHLine(cx - 10, cy + 9, 21, c);
      tft.drawFastVLine(cx - 10, cy - 10, 20, c);
      tft.drawLine(cx - 8, cy + 5, cx - 3, cy - 2, c);
      tft.drawLine(cx - 3, cy - 2, cx + 2, cy + 3, c);
      tft.drawLine(cx + 2, cy + 3, cx + 9, cy - 8, c);
      tft.drawLine(cx - 8, cy + 4, cx - 3, cy - 3, c);
      tft.drawLine(cx - 3, cy - 3, cx + 2, cy + 2, c);
      tft.drawLine(cx + 2, cy + 2, cx + 9, cy - 9, c);
      break;
    case 2:  // sol
      tft.fillCircle(cx, cy, 5, c);
      for (int k = 0; k < 8; k++) {
        float a = k * PI / 4;
        int x1 = cx + cos(a) * 8,  y1 = cy + sin(a) * 8;
        int x2 = cx + cos(a) * 11, y2 = cy + sin(a) * 11;
        tft.drawLine(x1, y1, x2, y2, c);
        tft.drawLine(x1 + 1, y1, x2 + 1, y2, c);
      }
      break;
    case 3:  // información
      tft.drawCircle(cx, cy, 10, c);
      tft.drawCircle(cx, cy, 9, c);
      tft.fillRect(cx - 1, cy - 1, 3, 7, c);
      tft.fillRect(cx - 1, cy - 5, 3, 3, c);
      break;
    case 4:  // ajustes
      for (int j = 0; j < 3; j++) {
        int yy = cy - 6 + j * 6;
        int kx = cx + (j == 0 ? -4 : (j == 1 ? 5 : -1));
        tft.drawFastHLine(cx - 10, yy, 21, c);
        tft.fillRect(kx - 2, yy - 2, 5, 5, c);
      }
      break;
  }
}

const char *TITULOS[] = { "Inicio", "Sensores", "Brillo", "Informacion", "Ajustes", "Prueba de color" };
const char *ETIQUETAS_NAV[] = { "Inicio", "Sensor", "Brillo", "Info", "Ajustes" };

int pestanaDe(Pantalla p) { return p == P_COLORES ? 4 : (int)p; }

void dibujarReloj() {
  unsigned long s = millis() / 1000;
  char buf[16];
  snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu", (s / 3600) % 100, (s / 60) % 60, s % 60);
  tft.fillRect(220, 0, W - 220, BAR_H - 1, C_BARRA);
  textoDer(buf, W - 10, 20, C_TENUE, &FreeSans9pt7b);
}

void dibujarBarraEstado() {
  tft.fillRect(0, 0, W, BAR_H, C_BARRA);
  tft.drawFastHLine(0, BAR_H - 1, W, C_BORDE);
  tft.fillCircle(14, BAR_H / 2, 4, dhtOk ? C_VERDE : C_NARANJA);   // indicador del sensor
  texto(TITULOS[pantalla], 26, 20, C_TEXTO, &FreeSansBold9pt7b);
  dibujarReloj();
}

void dibujarNav() {
  tft.fillRect(0, BAR_H, NAV_W, H - BAR_H, C_BARRA);
  tft.drawFastVLine(NAV_W - 1, BAR_H, H - BAR_H, C_BORDE);
  int activa = pestanaDe(pantalla);
  for (int i = 0; i < NAV_TABS; i++) {
    int y = BAR_H + i * TAB_H;
    bool sel = (i == activa);
    uint16_t fondo = sel ? C_SUP : C_BARRA;
    if (sel) {
      tft.fillRect(0, y, NAV_W - 1, TAB_H, C_SUP);
      tft.fillRect(0, y + 6, 3, TAB_H - 12, C_ACENTO);
    }
    icono(i, NAV_W / 2, y + 16, sel ? C_ACENTO : C_TENUE, fondo);
    tft.setFont(NULL);
    tft.setTextSize(1);
    tft.setTextColor(sel ? C_TEXTO : C_TENUE);
    tft.setCursor(NAV_W / 2 - strlen(ETIQUETAS_NAV[i]) * 3, y + 31);
    tft.print(ETIQUETAS_NAV[i]);
  }
}

void interruptor(int x, int y, bool on) {          // 42 x 22
  tft.fillRoundRect(x, y, 42, 22, 11, on ? C_ACENTO : C_BORDE);
  tft.fillCircle(on ? x + 31 : x + 11, y + 11, 8, C_TEXTO);
}

// Valor grande de una tarjeta de inicio (se llama cada segundo)
void valorTarjeta(const Boton &b) {
  int s = b.id - B_T_TEMP;                     // tarjeta -> sensor
  char val[12];
  formatoValor(s, val, sizeof(val));
  tft.fillRect(b.x + 8, b.y + 38, b.w - 12, 46, C_SUP);
  texto(val, b.x + 14, b.y + 72, C_TEXTO, &FreeSansBold18pt7b);
  tft.setFont(&FreeSans9pt7b);
  tft.setTextColor(C_TENUE);
  tft.print(" ");
  tft.print(UNIDAD_SENSOR[s]);
}

void dibujarBoton(const Boton &b, bool pres) {
  switch (b.estilo) {
    case E_BOTON: {
      uint16_t base = b.color;
      if (b.id == B_BR_AUTO && brilloAuto) base = C_VERDE;   // "Auto" encendido
      uint16_t bg = pres ? C_TEXTO : base;
      uint16_t fg = pres ? C_FONDO : C_TEXTO;
      tft.fillRoundRect(b.x, b.y, b.w, b.h, RADIO, bg);
      if (base == C_SUP2 && !pres) tft.drawRoundRect(b.x, b.y, b.w, b.h, RADIO, C_BORDE);
      int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
      if (!strcmp(b.texto, "-")) {
        tft.fillRoundRect(cx - 12, cy - 2, 24, 5, 2, fg);
      } else if (!strcmp(b.texto, "+")) {
        tft.fillRoundRect(cx - 12, cy - 2, 24, 5, 2, fg);
        tft.fillRoundRect(cx - 2, cy - 12, 5, 24, 2, fg);
      } else {
        textoEnCaja(b.texto, b.x, b.y, b.w, b.h, fg, &FreeSansBold9pt7b);
      }
      break;
    }
    case E_TARJETA:
      tft.fillRoundRect(b.x, b.y, b.w, b.h, RADIO, C_SUP);
      if (pres) {
        tft.drawRoundRect(b.x, b.y, b.w, b.h, RADIO, C_ACENTO);
        tft.drawRoundRect(b.x + 1, b.y + 1, b.w - 2, b.h - 2, RADIO - 1, C_ACENTO);
      }
      tft.fillRoundRect(b.x + 12, b.y + 12, 4, 18, 2, b.color);
      texto(b.texto, b.x + 22, b.y + 26, C_TENUE, &FreeSans9pt7b);
      valorTarjeta(b);
      break;
    case E_CHIP: {
      bool sel = (b.id - B_C_TEMP) == sensorElegido;
      tft.fillRoundRect(b.x, b.y, b.w, b.h, b.h / 2, sel || pres ? b.color : C_SUP);
      textoEnCaja(b.texto, b.x, b.y, b.w, b.h, sel || pres ? C_FONDO : C_TENUE, &FreeSans9pt7b);
      break;
    }
    case E_FILA: {
      tft.fillRect(b.x + 4, b.y + 3, b.w - 8, b.h - 6, pres ? C_SUP2 : C_SUP);
      texto(b.texto, b.x + 14, b.y + b.h / 2 + 6, C_TEXTO, &FreeSans9pt7b);
      int xd = b.x + b.w - 14;
      int cy = b.y + b.h / 2;
      if (b.id == B_ROT)         interruptor(xd - 42, cy - 11, girado);
      else if (b.id == B_PUNTOS) interruptor(xd - 42, cy - 11, mostrarToques);
      else {
        for (int k = 0; k < 2; k++) {                // flecha ">"
          tft.drawLine(xd - 7 + k, cy - 6, xd - 1 + k, cy, C_TENUE);
          tft.drawLine(xd - 1 + k, cy, xd - 7 + k, cy + 6, C_TENUE);
        }
      }
      if (b.y + b.h < CY + CH - 5)
        tft.drawFastHLine(b.x + 14, b.y + b.h - 1, b.w - 28, C_BORDE);
      break;
    }
    default: break;
  }
}

// Botones de la pantalla actual
Boton *botones(int &n) {
  switch (pantalla) {
    case P_INICIO:   n = 4; return btnInicio;
    case P_SENSORES: n = 4; return btnSensores;
    case P_BRILLO:   n = 3; return btnBrillo;
    case P_AJUSTES:  n = 5; return btnAjustes;
    case P_COLORES:  n = 1; return btnColores;
    default:         n = 0; return nullptr;
  }
}

Boton *buscarBoton(int id) {
  int n;
  Boton *bs = botones(n);
  for (int i = 0; i < n; i++) if (bs[i].id == id) return &bs[i];
  return nullptr;
}

// ============================================================================
// 6. CONTENIDO DE CADA PANTALLA
// ============================================================================
// --- Sensores: valor actual y gráfica del sensor elegido ---
void dibujarLecturaSensor() {
  int s = sensorElegido;
  char val[12], linea[48];
  formatoValor(s, val, sizeof(val));
  int y0 = CY + CHIP_H + 10;                       // parte superior de la tarjeta

  tft.fillRect(CX + 8, y0 + 4, CW - 16, 34, C_SUP);
  texto(val, CX + 14, y0 + 30, C_TEXTO, &FreeSansBold18pt7b);
  tft.setFont(&FreeSans9pt7b);
  tft.setTextColor(C_TENUE);
  tft.print(" ");
  tft.print(UNIDAD_SENSOR[s]);

  // Mínimo y máximo del historial
  float mn = 1e9, mx = -1e9;
  for (int i = 0; i < histLlenos; i++) {
    float v = datoHist(s, i);
    if (isnan(v)) continue;
    mn = min(mn, v);
    mx = max(mx, v);
  }
  if (mn > mx) snprintf(linea, sizeof(linea), "sin datos");
  else         snprintf(linea, sizeof(linea), "min %.1f", mn);
  // Mínimo y máximo en dos renglones pequeños a la derecha (fuente integrada)
  tft.setFont(NULL);
  tft.setTextSize(1);
  tft.setTextColor(C_TENUE);
  tft.setCursor(CX + CW - 14 - strlen(linea) * 6, y0 + 10);
  tft.print(linea);
  if (mn <= mx) {
    snprintf(linea, sizeof(linea), "max %.1f", mx);
    tft.setCursor(CX + CW - 14 - strlen(linea) * 6, y0 + 22);
    tft.print(linea);
  }
}

void dibujarGraficaSensor() {
  int s = sensorElegido;
  lienzo.fillScreen(C_SUP);
  for (int k = 1; k < 4; k++) lienzo.drawFastHLine(0, GR_H * k / 4, GR_W, C_BORDE);

  // Escala vertical automática con margen
  float mn = 1e9, mx = -1e9;
  for (int i = 0; i < histLlenos; i++) {
    float v = datoHist(s, i);
    if (!isnan(v)) { mn = min(mn, v); mx = max(mx, v); }
  }
  if (mn <= mx) {
    if (mx - mn < 2) { mn -= 1; mx += 1; }         // evita una escala "plana"
    float margen = (mx - mn) * 0.1;
    mn -= margen;
    mx += margen;
    int x0 = GR_W - histLlenos;                    // los datos llegan pegados a la derecha
    int xa = -1, ya = 0;
    for (int i = 0; i < histLlenos; i++) {
      float v = datoHist(s, i);
      if (isnan(v)) { xa = -1; continue; }         // hueco si no hubo lectura
      int x = x0 + i;
      int y = (GR_H - 2) - (int)((v - mn) / (mx - mn) * (GR_H - 4));
      if (xa >= 0) {
        lienzo.drawLine(xa, ya, x, y, COLOR_SENSOR[s]);
        lienzo.drawLine(xa, ya + 1, x, y + 1, COLOR_SENSOR[s]);
      }
      xa = x;
      ya = y;
    }
  }
  tft.drawRGBBitmap(GR_X, GR_Y, lienzo.getBuffer(), GR_W, GR_H);
}

void dibujarBrillo() {
  char buf[8];
  snprintf(buf, sizeof(buf), "%d%%", brillo * 100 / 255);
  tft.fillRect(CX + 8, CY + 34, CW - 16, 46, C_SUP);
  textoEnCaja(buf, CX, CY + 38, CW, 42, C_TEXTO, &FreeSansBold24pt7b);

  tft.fillRect(SL_X - 14, SL_CY - 13, SL_W + 28, 27, C_SUP);
  int w = map(brillo, 0, 255, 0, SL_W);
  tft.fillRoundRect(SL_X, SL_CY - 4, SL_W, 8, 4, C_BORDE);
  tft.fillRoundRect(SL_X, SL_CY - 4, max(w, 8), 8, 4, brilloAuto ? C_VERDE : C_ACENTO);
  tft.fillCircle(SL_X + w, SL_CY, 11, C_TEXTO);
  tft.fillCircle(SL_X + w, SL_CY, 4, brilloAuto ? C_VERDE : C_ACENTO);
}

const char *ETIQUETAS_INFO[] = { "Chip", "RAM libre", "Encendida", "DHT22", "Tactil" };

void actualizarInfo() {
  unsigned long s = millis() / 1000;
  char v[5][24];
  snprintf(v[0], 24, "%s", ESP.getChipModel());
  snprintf(v[1], 24, "%u KB", (unsigned)(ESP.getFreeHeap() / 1024));
  snprintf(v[2], 24, "%02lu:%02lu:%02lu", (s / 3600) % 100, (s / 60) % 60, s % 60);
  snprintf(v[3], 24, "%s", dhtOk ? "Conectado" : "Sin lectura");
  snprintf(v[4], 24, "%s", hayCalibracion ? "Calibrado" : "Sin calibrar");
  for (int i = 0; i < 5; i++) {
    int y = CY + i * FILA_H;
    // La columna de valores empieza justo después de cada etiqueta
    int16_t x1, y1;
    uint16_t tw, th;
    tft.setFont(&FreeSans9pt7b);
    tft.getTextBounds(ETIQUETAS_INFO[i], 0, 0, &x1, &y1, &tw, &th);
    int x0 = CX + 14 + tw + 10;
    tft.fillRect(x0, y + 6, CX + CW - 12 - x0, FILA_H - 10, C_SUP);
    textoDer(v[i], CX + CW - 14, y + 25, (i == 3 && !dhtOk) ? C_NARANJA : C_TEXTO, &FreeSans9pt7b);
  }
}

void dibujarContenido() {
  int n;
  Boton *bs = botones(n);
  switch (pantalla) {
    case P_INICIO:
      break;
    case P_SENSORES:
      tft.fillRoundRect(CX, CY + CHIP_H + 10, CW, CH - CHIP_H - 10, RADIO, C_SUP);
      dibujarLecturaSensor();
      dibujarGraficaSensor();
      break;
    case P_BRILLO:
      tft.fillRoundRect(CX, CY, CW, PANEL_H, RADIO, C_SUP);
      texto(brilloAuto ? "Automatico (sensor de luz)" : "Luz de fondo", CX + 14, CY + 24, C_TENUE, &FreeSans9pt7b);
      dibujarBrillo();
      break;
    case P_INFO:
      tft.fillRoundRect(CX, CY, CW, CH, RADIO, C_SUP);
      for (int i = 0; i < 5; i++) {
        int y = CY + i * FILA_H;
        texto(ETIQUETAS_INFO[i], CX + 14, y + 25, C_TENUE, &FreeSans9pt7b);
        if (i < 4) tft.drawFastHLine(CX + 14, y + FILA_H, CW - 28, C_BORDE);
      }
      actualizarInfo();
      break;
    case P_AJUSTES:
      tft.fillRoundRect(CX, CY, CW, CH, RADIO, C_SUP);
      break;
    case P_COLORES: {
      const uint16_t c[6] = { ILI9341_RED, ILI9341_GREEN, ILI9341_BLUE,
                              ILI9341_YELLOW, ILI9341_CYAN, ILI9341_MAGENTA };
      const char *nom[6] = { "Rojo", "Verde", "Azul", "Amar.", "Cian", "Mag." };
      int bw = (CW - 5 * 5) / 6;
      for (int i = 0; i < 6; i++) {
        int x = CX + i * (bw + 5);
        tft.fillRoundRect(x, CY, bw, 145, 6, c[i]);
        tft.setFont(NULL);
        tft.setTextSize(1);
        tft.setTextColor(C_TEXTO);
        tft.setCursor(x + bw / 2 - strlen(nom[i]) * 3, CY + 153);
        tft.print(nom[i]);
      }
      textoEnCaja("Toca para volver", CX, CY + 165, CW, 25, C_TENUE, &FreeSans9pt7b);
      break;
    }
  }
  for (int i = 0; i < n; i++) dibujarBoton(bs[i], false);
}

void irA(Pantalla p) {
  pantalla = p;
  pantallaCambio = true;
  tft.fillRect(NAV_W, BAR_H, W - NAV_W, H - BAR_H, C_FONDO);
  dibujarBarraEstado();
  dibujarNav();
  dibujarContenido();
}

// ============================================================================
// 7. ACCIONES
// ============================================================================
void cambiarBrillo(int v) {
  v = constrain(v, 10, 255);              // nunca totalmente apagada
  if (v == brillo) return;
  brillo = v;
  fijarBrillo(brillo);
  if (pantalla == P_BRILLO) dibujarBrillo();
}

void elegirSensor(Sensor s) {
  sensorElegido = s;
  if (pantalla == P_SENSORES) irA(P_SENSORES);
}

void accion(int id) {
  switch (id) {
    case B_T_TEMP:   sensorElegido = S_TEMP;   irA(P_SENSORES); break;
    case B_T_HUM:    sensorElegido = S_HUM;    irA(P_SENSORES); break;
    case B_T_LUZ:    sensorElegido = S_LUZ;    irA(P_SENSORES); break;
    case B_T_ANALOG: sensorElegido = S_ANALOG; irA(P_SENSORES); break;
    case B_C_TEMP:   elegirSensor(S_TEMP);   break;
    case B_C_HUM:    elegirSensor(S_HUM);    break;
    case B_C_LUZ:    elegirSensor(S_LUZ);    break;
    case B_C_ANALOG: elegirSensor(S_ANALOG); break;
    case B_BR_MENOS: brilloAuto = false; cambiarBrillo(brillo - 13); break;   // ~5 %
    case B_BR_MAS:   brilloAuto = false; cambiarBrillo(brillo + 13); break;
    case B_BR_AUTO:
      brilloAuto = !brilloAuto;
      prefs.putBool("auto", brilloAuto);
      irA(P_BRILLO);
      break;
    case B_CAL:  calibrar(); tft.fillScreen(C_FONDO); irA(P_AJUSTES); break;
    case B_PANT: asistentePantalla(); calibrar(); tft.fillScreen(C_FONDO); irA(P_AJUSTES); break;
    case B_ROT:
      girado = !girado;
      prefs.putBool("gir", girado);
      aplicarPantalla();
      tft.fillScreen(C_FONDO);
      irA(P_AJUSTES);
      break;
    case B_PUNTOS:    mostrarToques = !mostrarToques; break;
    case B_COLOR:     irA(P_COLORES); break;
    case B_VOLVER_AJ: irA(P_AJUSTES); break;
  }
}

// ============================================================================
// 8. EVENTOS TÁCTILES: presionar / mantener / soltar (lección 6)
// ============================================================================
int activo = B_NADA;
unsigned long tPresion = 0, tRepite = 0;

int detectar(int x, int y) {
  if (x < NAV_W && y >= BAR_H) return B_NAV + min((y - BAR_H) / TAB_H, NAV_TABS - 1);
  if (pantalla == P_BRILLO && y > SL_CY - 22 && y < SL_CY + 22 &&
      x > SL_X - 16 && x < SL_X + SL_W + 16) return B_SLIDER;
  int n;
  Boton *bs = botones(n);
  for (int i = 0; i < n; i++) {
    const Boton &b = bs[i];
    if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h) return b.id;
  }
  return B_NADA;
}

void moverSlider(int x) {
  brilloAuto = false;
  x = constrain(x, SL_X, SL_X + SL_W);
  cambiarBrillo(map(x, SL_X, SL_X + SL_W, 0, 255));
}

void alPresionar(int x, int y) {
  activo = detectar(x, y);
  tPresion = tRepite = millis();
  if (activo >= B_NAV) {
    const Pantalla destino[NAV_TABS] = { P_INICIO, P_SENSORES, P_BRILLO, P_INFO, P_AJUSTES };
    Pantalla d = destino[activo - B_NAV];
    if (d != pantalla) irA(d);
    activo = B_NADA;
  } else if (activo == B_SLIDER) {
    moverSlider(x);
  } else if (Boton *b = buscarBoton(activo)) {
    dibujarBoton(*b, true);
    pantallaCambio = false;
    accion(activo);
    if (pantallaCambio) activo = B_NADA;
  }
  if (mostrarToques) tft.fillCircle(x, y, 3, C_ROJO);
}

void alMantener(int x, int y) {
  if (activo == B_SLIDER) { moverSlider(x); return; }
  Boton *b = buscarBoton(activo);
  unsigned long t = millis();
  if (b && b->repetir && t - tPresion > 450 && t - tRepite > 80) {
    tRepite = t;
    accion(activo);
  }
}

void alSoltar() {
  if (Boton *b = buscarBoton(activo)) dibujarBoton(*b, false);
  if (activo == B_SLIDER || activo == B_BR_MENOS || activo == B_BR_MAS) {
    prefs.putUChar("bri", brillo);
    prefs.putBool("auto", brilloAuto);
    if (pantalla == P_BRILLO) irA(P_BRILLO);      // actualiza "Auto" apagado
  }
  activo = B_NADA;
}

// ============================================================================
// 9. SETUP Y LOOP
// ============================================================================
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  pinMode(PIN_SENSOR_ANALOG, INPUT);

  iniciarPantalla();                       // lee orientación, colores y brillo guardados
  brillo = prefs.getUChar("bri", 255);
  brilloAuto = prefs.getBool("auto", false);
  iniciarLedRGB();
  dht.begin();

  // Primera vez sin configuración de pantalla: asistente (lección 2)
  if (!prefs.isKey("ori")) asistentePantalla();

  iniciarTactil();
  calibrarSiHaceFalta();                   // lección 5

  for (int s = 0; s < N_SENSORES; s++)
    for (int i = 0; i < HIST; i++) historial[s][i] = NAN;

  tft.fillScreen(C_FONDO);
  irA(P_INICIO);
}

void loop() {
  static bool antes = false;
  static int tx = 0, ty = 0;
  static unsigned long ultimoToque = 0, ultimoSegundo = 0, ultimoDHT = 0;
  unsigned long ahora = millis();

  // --- Táctil con anti-rebote de 70 ms ---
  int x, y;
  if (leerToque(x, y)) { ultimoToque = ahora; tx = x; ty = y; }
  bool tocando = ultimoToque != 0 && ahora - ultimoToque < 70;

  if (tocando && !antes)      alPresionar(tx, ty);
  else if (tocando && antes)  alMantener(tx, ty);
  else if (!tocando && antes) alSoltar();
  antes = tocando;

  // --- DHT22: un dato cada 2 s (lección 8) ---
  if (ahora - ultimoDHT >= 2000) {
    ultimoDHT = ahora;
    bool estabaOk = dhtOk;
    leerDHT();
    if (dhtOk != estabaOk) dibujarBarraEstado();   // cambia el punto verde/naranja
  }

  // --- Cada segundo: sensores, historial y pantalla ---
  if (ahora - ultimoSegundo >= 1000) {
    ultimoSegundo = ahora;
    leerLuzYAnalog();
    guardarHistorial();

    if (brilloAuto && !isnan(valor[S_LUZ]))
      cambiarBrillo(map((int)valor[S_LUZ], 0, 100, 40, 255));

    // LED RGB: naranja si falta el DHT22, verde si todo va bien
    ledRGB(!dhtOk, true, false);

    dibujarReloj();
    if (pantalla == P_INICIO)   for (int i = 0; i < 4; i++) valorTarjeta(btnInicio[i]);
    if (pantalla == P_SENSORES) { dibujarLecturaSensor(); dibujarGraficaSensor(); }
    if (pantalla == P_INFO)     actualizarInfo();
  }

  // --- BOOT: 1 s = recalibrar táctil | 3 s = asistente de pantalla ---
  if (digitalRead(PIN_BOOT) == LOW) {
    unsigned long t = millis();
    while (digitalRead(PIN_BOOT) == LOW && millis() - t < 3000) delay(10);
    unsigned long dur = millis() - t;
    while (digitalRead(PIN_BOOT) == LOW) delay(10);
    if (dur >= 3000)      { asistentePantalla(); calibrar(); }
    else if (dur >= 1000) { calibrar(); }
    if (dur >= 1000) { tft.fillScreen(C_FONDO); irA(pantalla); }
  }

  delay(10);
}

/*
  RETOS FINALES
  1. Agrega una quinta tarjeta/pestaña para otro sensor (por ejemplo un
     BME280 por I2C en CN1: SDA = IO21, SCL = IO22).
  2. Guarda el historial en la microSD como archivo CSV (una fila por segundo).
  3. Agrega alarmas configurables por sensor con el LED RGB y la bocina.
  4. Conéctalo a WiFi y publica los datos en una página web o en MQTT.
*/
