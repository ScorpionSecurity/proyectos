/*
 ============================================================================
  LECCIÓN 17 - PROYECTO FINAL INTEGRAL: Estación IoT
 ============================================================================
  Qué integra (y de qué lección viene cada parte):
    - Interfaz táctil con pestañas, tarjetas y gráfica ......... L01-L11
    - Sensores: DHT22, luz (LDR) e IO35 .......................... L07-L09
    - Registro diario en microSD (un CSV por día) ............... L12
    - WiFi con reconexión y hora exacta por NTP ................. L13
    - MQTT: telemetría, estado retenido y órdenes remotas ....... L15
    - Tablero de Node-RED (flujo de la carpeta L16) ............. L16
    - Alarma de temperatura con LED, bocina y aviso en pantalla.  nuevo

  Pantallas (barra lateral):
    Inicio    Tarjetas de temperatura, humedad, luz e IO35.
    Sensor    Gráfica del sensor elegido (últimos 3.6 min).
    Red       WiFi, IP, MQTT, microSD y estado del DHT22.
    Brillo    Deslizador, -/+ y modo automático con el sensor de luz.
    Ajustes   Calibrar, ajustar pantalla, girar 180°, registro en SD y
              umbral de la alarma de temperatura.
  Barra de estado: título (o "ALARMA"), señal WiFi, MQTT, microSD y hora.

  Órdenes MQTT que acepta (BASE = MQTT_BASE de secretos.h):
    BASE/cmd/led      rojo | verde | azul | amarillo | apagado | auto
    BASE/cmd/brillo   0 a 100  ("auto" activa el brillo automático)
    BASE/cmd/mensaje  texto que aparece 6 s en la pantalla
    BASE/cmd/umbral   temperatura de alarma en °C (20 a 45)
  Publica BASE/telemetria cada 5 s y BASE/estado (retenido).

  Organización del código (pestañas del IDE):
    L17_Estacion_IoT.ino  Tipos, estado, interfaz, eventos, setup y loop
    red.ino               WiFi, hora NTP y MQTT
    registro.ino          microSD
    placa.h               mini-librería del curso
    secretos.h            WiFi y broker (no compartir)
  El IDE une todas las pestañas .ino en un solo programa: las variables
  globales se declaran aquí y las otras pestañas solo tienen funciones.

  Librerías: Adafruit ILI9341, Adafruit GFX, XPT2046_Touchscreen,
             DHT sensor library, PubSubClient.
  BOOT: 1 s = recalibrar táctil | 3 s = asistente de pantalla.
 ============================================================================
*/
#include "placa.h"
#include "secretos.h"
#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <SD.h>
#include <time.h>

// ============================================================================
// 1. TIPOS DE DATOS
// ============================================================================
enum Pantalla { P_INICIO, P_SENSORES, P_RED, P_BRILLO, P_AJUSTES };
enum Sensor { S_TEMP, S_HUM, S_LUZ, S_ANALOG, N_SENSORES };
enum Estilo { E_BOTON, E_TARJETA, E_FILA, E_CHIP, E_MINI };

enum IdBoton {
  B_NADA = 0,
  B_T_TEMP, B_T_HUM, B_T_LUZ, B_T_ANALOG,          // tarjetas de inicio
  B_C_TEMP, B_C_HUM, B_C_LUZ, B_C_ANALOG,          // chips del selector
  B_BR_MENOS, B_BR_AUTO, B_BR_MAS,                 // brillo
  B_CAL, B_PANT, B_ROT, B_SD, B_UMBRAL,            // filas de ajustes
  B_UMB_MENOS, B_UMB_MAS,                          // mini botones del umbral
  B_SLIDER = 50,
  B_NAV = 100
};

struct Boton {
  int16_t x, y, w, h;
  uint8_t id, estilo;
  const char *texto;
  uint16_t color;
  bool repetir;
};

// ============================================================================
// 2. RETÍCULA
// ============================================================================
const int BAR_H = 30, NAV_W = 64, NAV_TABS = 5;
const int TAB_H = (H - BAR_H) / NAV_TABS;          // 42
const int GAP = 10;
const int CX = NAV_W + GAP, CY = BAR_H + GAP;      // 74, 40
const int CW = W - NAV_W - 2 * GAP;                // 236
const int CH = H - BAR_H - 2 * GAP;                // 190
const int RADIO = 10;
const int TJ_W = (CW - GAP) / 2, TJ_H = (CH - GAP) / 2;
const int BT_W = (CW - 2 * GAP) / 3, BT_H = 60, BT_Y = CY + CH - BT_H;
const int PANEL_H = CH - BT_H - GAP;
const int FILA_H = CH / 5;                         // 38
const int CHIP_W = (CW - 3 * 6) / 4, CHIP_H = 28;
const int GR_X = CX + 10, GR_Y = CY + CHIP_H + 10 + 40, GR_W = CW - 20, GR_H = 100;
const int SL_X = CX + 22, SL_W = CW - 44, SL_CY = CY + 98;
GFXcanvas16 lienzo(GR_W, GR_H);

// ============================================================================
// 3. ESTADO
// ============================================================================
Pantalla pantalla = P_INICIO;
bool pantallaCambio = false;
Sensor sensorElegido = S_TEMP;
int  brillo = 255;
bool brilloAuto = false;

// Sensores
DHT dht(PIN_SENSOR_DIGITAL, DHT22);
const char *UNIDAD_SENSOR[N_SENSORES] = { "C", "%", "%", "%" };
const uint16_t COLOR_SENSOR[N_SENSORES] = { C_NARANJA, C_ACENTO, C_VERDE, C_MORADO };
float valor[N_SENSORES] = { NAN, NAN, NAN, NAN };
bool  dhtOk = false;
const int HIST = GR_W;
float historial[N_SENSORES][HIST];
int   histIndice = 0, histLlenos = 0;
float ldrFiltrado = -1, analogFiltrado = -1;
int   ldrMin = 4095, ldrMax = 0;
#define MAS_LUZ_MENOR_VALOR true                   // ver lección 7

// Alarma
float umbralAlarma = 30.0;                         // °C
bool  alarma = false;

// Red (funciones en red.ino)
WiFiClient clienteRed;
PubSubClient mqtt(clienteRed);
char idCliente[32];
bool horaOk = false;
unsigned long enviadosMqtt = 0;
bool ledManual = false;                            // true = el LED lo controla cmd/led
unsigned long tLedManual = 0;
char mensajeRemoto[41] = "";
unsigned long tMensaje = 0;

// microSD (funciones en registro.ino)
SPIClass sdSPI(VSPI);
bool sdOk = false;
bool registrando = true;
unsigned long filasSD = 0;

// ============================================================================
// 4. BOTONES DE CADA PANTALLA
// ============================================================================
Boton btnInicio[] = {
  { CX,              CY,              TJ_W, TJ_H, B_T_TEMP,   E_TARJETA, "Temp.",   C_NARANJA, false },
  { CX + TJ_W + GAP, CY,              TJ_W, TJ_H, B_T_HUM,    E_TARJETA, "Humedad", C_ACENTO,  false },
  { CX,              CY + TJ_H + GAP, TJ_W, TJ_H, B_T_LUZ,    E_TARJETA, "Luz",     C_VERDE,   false },
  { CX + TJ_W + GAP, CY + TJ_H + GAP, TJ_W, TJ_H, B_T_ANALOG, E_TARJETA, "IO35",    C_MORADO,  false },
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
// Los mini botones van ANTES que su fila para que el toque los encuentre primero
Boton btnAjustes[] = {
  { CX + CW - 138, CY + 4 * FILA_H + 6, 34, FILA_H - 12, B_UMB_MENOS, E_MINI, "-", C_SUP2, true },
  { CX + CW - 48,  CY + 4 * FILA_H + 6, 34, FILA_H - 12, B_UMB_MAS,   E_MINI, "+", C_SUP2, true },
  { CX, CY + 0 * FILA_H, CW, FILA_H, B_CAL,    E_FILA, "Calibrar tactil",    0, false },
  { CX, CY + 1 * FILA_H, CW, FILA_H, B_PANT,   E_FILA, "Ajustar pantalla",   0, false },
  { CX, CY + 2 * FILA_H, CW, FILA_H, B_ROT,    E_FILA, "Girar pantalla 180", 0, false },
  { CX, CY + 3 * FILA_H, CW, FILA_H, B_SD,     E_FILA, "Registro en SD",     0, false },
  { CX, CY + 4 * FILA_H, CW, FILA_H, B_UMBRAL, E_FILA, "Alarma",             0, false },
};

// ============================================================================
// 5. SENSORES
// ============================================================================
void leerLuzYAnalog() {
  int crudo = analogRead(PIN_LDR);
  ldrFiltrado = (ldrFiltrado < 0) ? crudo : 0.85 * ldrFiltrado + 0.15 * crudo;
  ldrMin = min(ldrMin, (int)ldrFiltrado);
  ldrMax = max(ldrMax, (int)ldrFiltrado);
  if (ldrMax - ldrMin >= 20) {
    int pct = map((int)ldrFiltrado, ldrMin, ldrMax, 0, 100);
    valor[S_LUZ] = constrain(MAS_LUZ_MENOR_VALOR ? 100 - pct : pct, 0, 100);
  }
  int mv = analogReadMilliVolts(PIN_SENSOR_ANALOG);
  analogFiltrado = (analogFiltrado < 0) ? mv : 0.8 * analogFiltrado + 0.2 * mv;
  valor[S_ANALOG] = constrain(analogFiltrado * 100.0 / 3300, 0, 100);
}

void leerDHT() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  dhtOk = !(isnan(h) || isnan(t));
  valor[S_TEMP] = t;
  valor[S_HUM]  = h;
}

void guardarHistorial() {
  for (int s = 0; s < N_SENSORES; s++) historial[s][histIndice] = valor[s];
  histIndice = (histIndice + 1) % HIST;
  if (histLlenos < HIST) histLlenos++;
}

float datoHist(int s, int i) {
  int inicio = (histIndice - histLlenos + HIST) % HIST;
  return historial[s][(inicio + i) % HIST];
}

void formatoValor(int s, char *buf, int n) {
  if (isnan(valor[s])) snprintf(buf, n, "--");
  else if (s == S_TEMP) snprintf(buf, n, "%.1f", valor[s]);
  else snprintf(buf, n, "%.0f", valor[s]);
}

// ============================================================================
// 6. ALARMA Y SALIDAS
// ============================================================================
void bip(int frecuencia, int ms) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BOCINA, frecuencia); delay(ms); ledcWriteTone(PIN_BOCINA, 0);
#else
  ledcWriteTone(2, frecuencia); delay(ms); ledcWriteTone(2, 0);
#endif
}

// Revisa la temperatura contra el umbral, con histéresis de 0.5 °C
void revisarAlarma() {
  bool antes = alarma;
  if (!isnan(valor[S_TEMP])) {
    if (valor[S_TEMP] >= umbralAlarma) alarma = true;
    if (valor[S_TEMP] < umbralAlarma - 0.5) alarma = false;
  }
  if (alarma != antes) dibujarBarraEstado();
}

// LED: rojo = alarma | verde = MQTT conectado | azul = solo WiFi | amarillo = sin red
void actualizarLed() {
  if (ledManual && millis() - tLedManual < 30000) return;   // orden remota: 30 s
  ledManual = false;
  if (alarma)                              ledRGB(true, false, false);
  else if (mqtt.connected())               ledRGB(false, true, false);
  else if (WiFi.status() == WL_CONNECTED)  ledRGB(false, false, true);
  else                                     ledRGB(true, true, false);
}

// ============================================================================
// 7. COMPONENTES DE LA INTERFAZ
// ============================================================================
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
      for (int k = 0; k < 2; k++) {
        tft.drawLine(cx - 8, cy + 5 - k, cx - 3, cy - 2 - k, c);
        tft.drawLine(cx - 3, cy - 2 - k, cx + 2, cy + 3 - k, c);
        tft.drawLine(cx + 2, cy + 3 - k, cx + 9, cy - 8 - k, c);
      }
      break;
    case 2:  // WiFi: tres arcos y un punto
      for (int r = 4; r <= 12; r += 4) {
        for (int a = -45; a <= 45; a += 3) {
          float rad = (a - 90) * PI / 180;
          tft.drawPixel(cx + cos(rad) * r, cy + 6 + sin(rad) * r, c);
          tft.drawPixel(cx + cos(rad) * (r + 1), cy + 6 + sin(rad) * (r + 1), c);
        }
      }
      tft.fillCircle(cx, cy + 6, 2, c);
      break;
    case 3:  // sol
      tft.fillCircle(cx, cy, 5, c);
      for (int k = 0; k < 8; k++) {
        float a = k * PI / 4;
        tft.drawLine(cx + cos(a) * 8, cy + sin(a) * 8, cx + cos(a) * 11, cy + sin(a) * 11, c);
      }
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

const char *TITULOS[] = { "Inicio", "Sensores", "Red", "Brillo", "Ajustes" };
const char *ETIQUETAS_NAV[] = { "Inicio", "Sensor", "Red", "Brillo", "Ajustes" };

// Indicadores de la barra de estado: WiFi, MQTT, microSD y hora
void dibujarIndicadores() {
  tft.fillRect(186, 0, W - 186, BAR_H - 1, C_BARRA);
  // WiFi: 3 barras según la señal
  bool wifi = WiFi.status() == WL_CONNECTED;
  int rssi = WiFi.RSSI();
  int nivel = !wifi ? 0 : rssi > -60 ? 3 : rssi > -72 ? 2 : 1;
  for (int i = 0; i < 3; i++) {
    int h = 5 + i * 4;
    tft.fillRect(192 + i * 5, 21 - h, 3, h, i < nivel ? C_TEXTO : C_SUP2);
  }
  // MQTT: punto verde o gris
  tft.fillCircle(216, 15, 4, mqtt.connected() ? C_VERDE : C_SUP2);
  // microSD: tarjetita (verde si está grabando)
  uint16_t cSD = !sdOk ? C_SUP2 : (registrando ? C_VERDE : C_TENUE);
  tft.fillRect(227, 9, 9, 12, cSD);
  tft.fillTriangle(233, 9, 236, 9, 236, 12, C_BARRA);
  // Hora real (o tiempo encendida si aún no hay NTP)
  char buf[12];
  horaTexto(buf, sizeof(buf));
  textoDer(buf, W - 8, 20, C_TENUE, &FreeSansBold9pt7b);
}

void dibujarBarraEstado() {
  tft.fillRect(0, 0, 186, BAR_H, alarma ? C_ROJO : C_BARRA);
  tft.drawFastHLine(0, BAR_H - 1, W, C_BORDE);
  if (alarma) {
    char t[24];
    snprintf(t, sizeof(t), "ALARMA %.1f C", valor[S_TEMP]);
    texto(t, 10, 20, C_TEXTO, &FreeSansBold9pt7b);
  } else {
    tft.fillCircle(14, BAR_H / 2, 4, dhtOk ? C_VERDE : C_NARANJA);
    texto(TITULOS[pantalla], 26, 20, C_TEXTO, &FreeSansBold9pt7b);
  }
  dibujarIndicadores();
}

void dibujarNav() {
  tft.fillRect(0, BAR_H, NAV_W, H - BAR_H, C_BARRA);
  tft.drawFastVLine(NAV_W - 1, BAR_H, H - BAR_H, C_BORDE);
  for (int i = 0; i < NAV_TABS; i++) {
    int y = BAR_H + i * TAB_H;
    bool sel = (i == (int)pantalla);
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

void interruptor(int x, int y, bool on) {
  tft.fillRoundRect(x, y, 42, 22, 11, on ? C_ACENTO : C_BORDE);
  tft.fillCircle(on ? x + 31 : x + 11, y + 11, 8, C_TEXTO);
}

void valorTarjeta(const Boton &b) {
  int s = b.id - B_T_TEMP;
  char val[12];
  formatoValor(s, val, sizeof(val));
  tft.fillRect(b.x + 8, b.y + 38, b.w - 12, 46, C_SUP);
  bool caliente = (s == S_TEMP && alarma);
  texto(val, b.x + 14, b.y + 72, caliente ? C_ROJO : C_TEXTO, &FreeSansBold18pt7b);
  tft.setFont(&FreeSans9pt7b);
  tft.setTextColor(C_TENUE);
  tft.print(" ");
  tft.print(UNIDAD_SENSOR[s]);
}

void dibujarValorUmbral() {
  char t[12];
  snprintf(t, sizeof(t), "%.0f C", umbralAlarma);
  int x0 = CX + CW - 104;                         // entre los mini botones
  tft.fillRect(x0, CY + 4 * FILA_H + 6, 56, FILA_H - 12, C_SUP);
  textoEnCaja(t, x0, CY + 4 * FILA_H + 6, 56, FILA_H - 12, C_TEXTO, &FreeSansBold9pt7b);
}

void dibujarBoton(const Boton &b, bool pres) {
  switch (b.estilo) {
    case E_BOTON: {
      uint16_t base = (b.id == B_BR_AUTO && brilloAuto) ? C_VERDE : b.color;
      uint16_t bg = pres ? C_TEXTO : base, fg = pres ? C_FONDO : C_TEXTO;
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
    case E_MINI: {                                // botoncito -/+ dentro de una fila
      tft.fillRoundRect(b.x, b.y, b.w, b.h, 6, pres ? C_TEXTO : C_SUP2);
      uint16_t fg = pres ? C_FONDO : C_TEXTO;
      int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
      tft.fillRect(cx - 6, cy - 1, 13, 3, fg);
      if (!strcmp(b.texto, "+")) tft.fillRect(cx - 1, cy - 6, 3, 13, fg);
      break;
    }
    case E_TARJETA:
      tft.fillRoundRect(b.x, b.y, b.w, b.h, RADIO, C_SUP);
      if (pres) tft.drawRoundRect(b.x, b.y, b.w, b.h, RADIO, C_ACENTO);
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
      int xd = b.x + b.w - 14, cy = b.y + b.h / 2;
      if (b.id == B_ROT)      interruptor(xd - 42, cy - 11, girado);
      else if (b.id == B_SD)  interruptor(xd - 42, cy - 11, registrando);
      else if (b.id == B_UMBRAL) {
        dibujarBoton(btnAjustes[0], false);       // los mini botones se dibujan
        dibujarBoton(btnAjustes[1], false);       // encima de su fila
        dibujarValorUmbral();
      } else {
        for (int k = 0; k < 2; k++) {
          tft.drawLine(xd - 7 + k, cy - 6, xd - 1 + k, cy, C_TENUE);
          tft.drawLine(xd - 1 + k, cy, xd - 7 + k, cy + 6, C_TENUE);
        }
      }
      if (b.y + b.h < CY + CH - 5) tft.drawFastHLine(b.x + 14, b.y + b.h - 1, b.w - 28, C_BORDE);
      break;
    }
  }
}

Boton *botones(int &n) {
  switch (pantalla) {
    case P_INICIO:   n = 4; return btnInicio;
    case P_SENSORES: n = 4; return btnSensores;
    case P_BRILLO:   n = 3; return btnBrillo;
    case P_AJUSTES:  n = 7; return btnAjustes;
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
// 8. CONTENIDO DE CADA PANTALLA
// ============================================================================
void dibujarLecturaSensor() {
  int s = sensorElegido;
  char val[12], linea[24];
  formatoValor(s, val, sizeof(val));
  int y0 = CY + CHIP_H + 10;
  tft.fillRect(CX + 8, y0 + 4, CW - 16, 34, C_SUP);
  texto(val, CX + 14, y0 + 30, C_TEXTO, &FreeSansBold18pt7b);
  tft.setFont(&FreeSans9pt7b);
  tft.setTextColor(C_TENUE);
  tft.print(" ");
  tft.print(UNIDAD_SENSOR[s]);

  float mn = 1e9, mx = -1e9;
  for (int i = 0; i < histLlenos; i++) {
    float v = datoHist(s, i);
    if (!isnan(v)) { mn = min(mn, v); mx = max(mx, v); }
  }
  tft.setFont(NULL);
  tft.setTextSize(1);
  tft.setTextColor(C_TENUE);
  if (mn <= mx) {
    snprintf(linea, sizeof(linea), "min %.1f", mn);
    tft.setCursor(CX + CW - 14 - strlen(linea) * 6, y0 + 10);
    tft.print(linea);
    snprintf(linea, sizeof(linea), "max %.1f", mx);
    tft.setCursor(CX + CW - 14 - strlen(linea) * 6, y0 + 22);
    tft.print(linea);
  }
}

void dibujarGraficaSensor() {
  int s = sensorElegido;
  lienzo.fillScreen(C_SUP);
  for (int k = 1; k < 4; k++) lienzo.drawFastHLine(0, GR_H * k / 4, GR_W, C_BORDE);
  float mn = 1e9, mx = -1e9;
  for (int i = 0; i < histLlenos; i++) {
    float v = datoHist(s, i);
    if (!isnan(v)) { mn = min(mn, v); mx = max(mx, v); }
  }
  if (s == S_TEMP && mn <= mx) {                   // línea del umbral de alarma
    mn = min(mn, umbralAlarma - 1);
    mx = max(mx, umbralAlarma + 1);
  }
  if (mn <= mx) {
    if (mx - mn < 2) { mn -= 1; mx += 1; }
    float m = (mx - mn) * 0.1;
    mn -= m;
    mx += m;
    if (s == S_TEMP) {
      int yu = (GR_H - 2) - (int)((umbralAlarma - mn) / (mx - mn) * (GR_H - 4));
      for (int x = 0; x < GR_W; x += 6) lienzo.drawFastHLine(x, yu, 3, C_ROJO);
    }
    int x0 = GR_W - histLlenos, xa = -1, ya = 0;
    for (int i = 0; i < histLlenos; i++) {
      float v = datoHist(s, i);
      if (isnan(v)) { xa = -1; continue; }
      int x = x0 + i, y = (GR_H - 2) - (int)((v - mn) / (mx - mn) * (GR_H - 4));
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
  uint16_t c = brilloAuto ? C_VERDE : C_ACENTO;
  tft.fillRoundRect(SL_X, SL_CY - 4, SL_W, 8, 4, C_BORDE);
  tft.fillRoundRect(SL_X, SL_CY - 4, max(w, 8), 8, 4, c);
  if (!brilloAuto) {                                // perilla solo en manual (lección 7)
    tft.fillCircle(SL_X + w, SL_CY, 11, C_TEXTO);
    tft.fillCircle(SL_X + w, SL_CY, 4, c);
  }
}

const char *ETIQUETAS_RED[] = { "WiFi", "IP", "MQTT", "microSD", "DHT22" };

void actualizarRed() {
  char v[5][32];
  bool wifi = WiFi.status() == WL_CONNECTED;
  int rssi = WiFi.RSSI();
  const char *calidad = rssi > -60 ? "excelente" : rssi > -72 ? "buena" : "debil";
  if (wifi) snprintf(v[0], 32, "%d dBm %s", rssi, calidad);
  else      snprintf(v[0], 32, "Conectando...");
  snprintf(v[1], 32, "%s", wifi ? WiFi.localIP().toString().c_str() : "--");
  if (mqtt.connected()) snprintf(v[2], 32, "Conectado (%lu)", enviadosMqtt);
  else                  snprintf(v[2], 32, "Desconectado");
  if (!sdOk)            snprintf(v[3], 32, "Sin tarjeta");
  else if (registrando) snprintf(v[3], 32, "Grabando (%lu)", filasSD);
  else                  snprintf(v[3], 32, "En pausa");
  snprintf(v[4], 32, "%s", dhtOk ? "Conectado" : "Sin lectura");
  const bool ok[5] = { wifi, wifi, mqtt.connected(), sdOk, dhtOk };

  for (int i = 0; i < 5; i++) {
    int y = CY + i * FILA_H;
    int16_t x1, y1;
    uint16_t tw, th;
    tft.setFont(&FreeSans9pt7b);
    tft.getTextBounds(ETIQUETAS_RED[i], 0, 0, &x1, &y1, &tw, &th);
    int x0 = CX + 26 + tw + 10;
    tft.fillRect(x0, y + 6, CX + CW - 12 - x0, FILA_H - 10, C_SUP);
    tft.fillCircle(CX + 16, y + FILA_H / 2, 3, ok[i] ? C_VERDE : C_NARANJA);
    textoDer(v[i], CX + CW - 14, y + 25, ok[i] ? C_TEXTO : C_NARANJA, &FreeSans9pt7b);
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
    case P_RED:
      tft.fillRoundRect(CX, CY, CW, CH, RADIO, C_SUP);
      for (int i = 0; i < 5; i++) {
        int y = CY + i * FILA_H;
        texto(ETIQUETAS_RED[i], CX + 26, y + 25, C_TENUE, &FreeSans9pt7b);
        if (i < 4) tft.drawFastHLine(CX + 14, y + FILA_H, CW - 28, C_BORDE);
      }
      actualizarRed();
      break;
    case P_BRILLO:
      tft.fillRoundRect(CX, CY, CW, PANEL_H, RADIO, C_SUP);
      texto(brilloAuto ? "Automatico (sensor de luz)" : "Manual: arrastra la barra", CX + 14, CY + 24, C_TENUE, &FreeSans9pt7b);
      dibujarBrillo();
      break;
    case P_AJUSTES:
      tft.fillRoundRect(CX, CY, CW, CH, RADIO, C_SUP);
      for (int i = 2; i < n; i++) dibujarBoton(bs[i], false);   // filas (dibujan sus mini botones)
      return;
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

// Mensaje remoto (cmd/mensaje): franja sobre el contenido durante 6 s
void dibujarMensajeRemoto() {
  tft.fillRoundRect(CX, H - 46, CW, 40, 8, C_MORADO);
  textoEnCaja(mensajeRemoto, CX, H - 46, CW, 40, C_TEXTO, &FreeSansBold9pt7b);
}

// ============================================================================
// 9. ACCIONES
// ============================================================================
void cambiarBrillo(int v) {
  v = constrain(v, 10, 255);
  if (v == brillo) return;
  brillo = v;
  fijarBrillo(brillo);
  if (pantalla == P_BRILLO) dibujarBrillo();
}

void cambiarUmbral(float u) {
  umbralAlarma = constrain(u, 20.0f, 45.0f);
  prefs.putFloat("umbral", umbralAlarma);
  revisarAlarma();
  if (pantalla == P_AJUSTES) dibujarValorUmbral();
}

void accion(int id) {
  switch (id) {
    case B_T_TEMP:   sensorElegido = S_TEMP;   irA(P_SENSORES); break;
    case B_T_HUM:    sensorElegido = S_HUM;    irA(P_SENSORES); break;
    case B_T_LUZ:    sensorElegido = S_LUZ;    irA(P_SENSORES); break;
    case B_T_ANALOG: sensorElegido = S_ANALOG; irA(P_SENSORES); break;
    case B_C_TEMP:   sensorElegido = S_TEMP;   irA(P_SENSORES); break;
    case B_C_HUM:    sensorElegido = S_HUM;    irA(P_SENSORES); break;
    case B_C_LUZ:    sensorElegido = S_LUZ;    irA(P_SENSORES); break;
    case B_C_ANALOG: sensorElegido = S_ANALOG; irA(P_SENSORES); break;
    case B_BR_MENOS: brilloAuto = false; cambiarBrillo(brillo - 13); break;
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
    case B_SD:
      registrando = !registrando;
      prefs.putBool("sd", registrando);
      break;
    case B_UMB_MENOS: cambiarUmbral(umbralAlarma - 1); break;
    case B_UMB_MAS:   cambiarUmbral(umbralAlarma + 1); break;
  }
}

// ============================================================================
// 10. EVENTOS TÁCTILES (lección 6)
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
    if (b.id == B_UMBRAL) continue;                 // la fila del umbral no es botón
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
    Pantalla d = (Pantalla)(activo - B_NAV);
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
}

void alMantener(int x, int y) {
  if (activo == B_SLIDER) { moverSlider(x); return; }
  Boton *b = buscarBoton(activo);
  unsigned long t = millis();
  if (b && b->repetir && t - tPresion > 450 && t - tRepite > 120) {
    tRepite = t;
    accion(activo);
  }
}

void alSoltar() {
  if (Boton *b = buscarBoton(activo)) dibujarBoton(*b, false);
  if (activo == B_SLIDER || activo == B_BR_MENOS || activo == B_BR_MAS) {
    prefs.putUChar("bri", brillo);
    prefs.putBool("auto", brilloAuto);
    if (pantalla == P_BRILLO) irA(P_BRILLO);
  }
  activo = B_NADA;
}

// ============================================================================
// 11. SETUP Y LOOP
// ============================================================================
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  pinMode(PIN_SENSOR_ANALOG, INPUT);

  iniciarPantalla();
  brillo       = prefs.getUChar("bri", 255);
  brilloAuto   = prefs.getBool("auto", false);
  registrando  = prefs.getBool("sd", true);
  umbralAlarma = prefs.getFloat("umbral", 30.0);
  iniciarLedRGB();
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BOCINA, 2000, 8);
#else
  ledcSetup(2, 2000, 8);
  ledcAttachPin(PIN_BOCINA, 2);
#endif
  dht.begin();

  if (!prefs.isKey("ori")) asistentePantalla();
  iniciarTactil();
  calibrarSiHaceFalta();

  for (int s = 0; s < N_SENSORES; s++)
    for (int i = 0; i < HIST; i++) historial[s][i] = NAN;

  sdOk = iniciarSD();          // registro.ino
  iniciarRed();                // red.ino

  tft.fillScreen(C_FONDO);
  irA(P_INICIO);
}

void loop() {
  static bool antes = false;
  static int tx = 0, ty = 0;
  static unsigned long ultimoToque = 0, tSeg = 0, tDHT = 0, tPub = 0, tSD = 0, tBip = 0;
  unsigned long ahora = millis();

  // --- Red: WiFi, NTP y MQTT (no bloquea) ---
  mantenerRed();

  // --- Táctil ---
  int x, y;
  if (leerToque(x, y)) { ultimoToque = ahora; tx = x; ty = y; }
  bool tocando = ultimoToque != 0 && ahora - ultimoToque < 70;
  if (tocando && !antes)      alPresionar(tx, ty);
  else if (tocando && antes)  alMantener(tx, ty);
  else if (!tocando && antes) alSoltar();
  antes = tocando;

  // --- DHT22 cada 2 s ---
  if (ahora - tDHT >= 2000) {
    tDHT = ahora;
    bool estabaOk = dhtOk;
    leerDHT();
    revisarAlarma();
    if (dhtOk != estabaOk) dibujarBarraEstado();
  }

  // --- Cada segundo: sensores, historial, LED y pantalla ---
  if (ahora - tSeg >= 1000) {
    tSeg = ahora;
    leerLuzYAnalog();
    guardarHistorial();
    if (brilloAuto && !isnan(valor[S_LUZ])) cambiarBrillo(map((int)valor[S_LUZ], 0, 100, 40, 255));
    actualizarLed();

    if (alarma) dibujarBarraEstado(); else dibujarIndicadores();
    if (mensajeRemoto[0] && ahora - tMensaje > 6000) {      // quitar el mensaje remoto
      mensajeRemoto[0] = '\0';
      irA(pantalla);
    }
    if (!mensajeRemoto[0]) {
      if (pantalla == P_INICIO)   for (int i = 0; i < 4; i++) valorTarjeta(btnInicio[i]);
      if (pantalla == P_SENSORES) { dibujarLecturaSensor(); dibujarGraficaSensor(); }
      if (pantalla == P_RED)      actualizarRed();
    }
  }

  // --- MQTT: telemetría cada 5 s ---
  if (mqtt.connected() && ahora - tPub >= 5000) {
    tPub = ahora;
    publicarTelemetria();
  }

  // --- microSD: una fila cada 10 s ---
  if (sdOk && registrando && ahora - tSD >= 10000) {
    tSD = ahora;
    registrarSD();
  }

  // --- Alarma sonora cada 3 s ---
  if (alarma && ahora - tBip >= 3000) {
    tBip = ahora;
    bip(2200, 60);
  }

  // --- BOOT: 1 s = recalibrar | 3 s = asistente ---
  if (digitalRead(PIN_BOOT) == LOW) {
    unsigned long t = millis();
    while (digitalRead(PIN_BOOT) == LOW && millis() - t < 3000) delay(10);
    unsigned long dur = millis() - t;
    while (digitalRead(PIN_BOOT) == LOW) delay(10);
    if (dur >= 3000)      { asistentePantalla(); calibrar(); }
    else if (dur >= 1000) { calibrar(); }
    if (dur >= 1000) { tft.fillScreen(C_FONDO); irA(pantalla); }
  }

  delay(5);
}
