/*
 ============================================================================
  placa.h  -  La "mini librería" del curso para la ESP32-2432S024 (2.4")
 ============================================================================

  Este archivo se copia, sin cambios, en la carpeta de cada lección
  (de la L01 a la L11). El Arduino IDE lo muestra como una pestaña más.

  ¿Por qué un archivo aparte?
    - Los pines y la configuración de la pantalla son iguales en todas las
      lecciones. Escribirlos una sola vez evita errores de copia.
    - Cada lección "abre" una parte nueva de este archivo:

        Sección                      Se explica en
        ---------------------------  -------------
        1. Pines de la placa         L00 / L01
        2. Pantalla y orientación    L01 / L02
        3. Luz de fondo (PWM)        L07
        4. LED RGB                   L00 / L06
        5. Texto                     L03
        6. Táctil y calibración      L05
        7. Asistente de pantalla     L02
        8. Botón simple              L09 en adelante

  Librerías necesarias (Programa > Incluir librería > Administrar bibliotecas):
    - Adafruit ILI9341        (instala también Adafruit GFX Library)
    - XPT2046_Touchscreen     (de Paul Stoffregen)

  Placa en el Arduino IDE: "ESP32 Dev Module".
 ============================================================================
*/
#pragma once   // evita que el archivo se incluya dos veces

#include <SPI.h>
#include <Preferences.h>          // memoria flash para guardar ajustes
#include <Adafruit_GFX.h>         // dibujo: líneas, figuras, texto
#include <Adafruit_ILI9341.h>     // controlador de la pantalla
#include <XPT2046_Touchscreen.h>  // controlador del táctil resistivo
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold24pt7b.h>

// ============================================================================
// 1. PINES DE LA PLACA
//    Fuente: pinout de la CYD ESP32-2432S024 (variante R, táctil resistivo)
// ============================================================================
// --- Pantalla (bus SPI "HSPI") ---
#define TFT_SCK    14   // reloj del bus SPI
#define TFT_MOSI   13   // datos ESP32 -> pantalla
#define TFT_MISO   12   // datos pantalla -> ESP32
#define TFT_CS     15   // "chip select": elige la pantalla en el bus
#define TFT_DC      2   // data/command: indica si enviamos un dato o una orden
#define TFT_RST    -1   // el reset está unido al botón EN (no tiene GPIO)
#define TFT_BL     27   // luz de fondo (HIGH = encendida)

// --- Táctil resistivo XPT2046 (comparte el bus SPI de la pantalla) ---
#define T_CS       33
#define T_IRQ      36   // se pone en LOW cuando hay un toque

// --- Componentes integrados ---
// OJO: algunos pinouts publicados dicen verde=16 y azul=17, pero en la
// placa del curso se comprobó (lección 0) que están al revés: verde=17, azul=16.
// Si tu LED muestra azul cuando pides verde, intercambia estos dos números.
#define LED_R       4   // LED RGB: rojo   (se enciende con LOW)
#define LED_G      17   // LED RGB: verde  (se enciende con LOW)
#define LED_B      16   // LED RGB: azul   (se enciende con LOW)
#define PIN_LDR    34   // sensor de luz (fotorresistencia), solo entrada
#define PIN_BOCINA 26   // salida al amplificador de la bocina (conector SPK)
#define PIN_BOOT    0   // botón BOOT (LOW = presionado)

// --- Conectores de expansión para sensores ---
//     P3:  IO21, IO22, IO35, GND
//     CN1: 3.3V, IO21, IO22, GND   (con resistencia pull-up, ideal para I2C)
#define PIN_SENSOR_DIGITAL 22   // p. ej. DHT22 (lección 8)
#define PIN_SENSOR_ANALOG  35   // p. ej. potenciómetro (lección 9). ¡Máximo 3.3 V!
#define I2C_SDA            21
#define I2C_SCL            22

// --- Ranura microSD (bus SPI "VSPI", independiente de la pantalla) ---
#define SD_CS               5
#define SD_SCK             18
#define SD_MISO            19
#define SD_MOSI            23

// ============================================================================
// 2. PANTALLA Y ORIENTACIÓN
// ============================================================================
// Tamaño lógico con el que dibujamos: siempre horizontal, 320 x 240 píxeles.
const int W = 320;
const int H = 240;

// Valores por defecto de orientación y color. Si ya corriste la lección 2
// (o el Panel Pro), se usan los valores que guardaste allí.
#define ORIENTACION_DEFECTO 0x40   // registro MADCTL: opción 7 de 8 (ver lección 2)
#define MODO_COLOR_DEFECTO  0      // bit0 = orden BGR, bit1 = invertir colores

// Las 8 orientaciones posibles del controlador (combinaciones de MV, MX, MY)
const uint8_t OPCIONES_ORIENTACION[8] = { 0x20, 0xE0, 0x60, 0xA0, 0x00, 0xC0, 0x40, 0x80 };

// La librería Adafruit solo conoce 4 rotaciones "estándar". Esta clase hija
// nos deja escribir directamente el registro MADCTL del controlador, que
// decide hacia dónde se dibujan las filas y columnas, y le avisa a la
// librería que trabajaremos en 320 x 240.
class PantallaTFT : public Adafruit_ILI9341 {
 public:
  PantallaTFT(SPIClass *s, int8_t dc, int8_t cs, int8_t rst)
    : Adafruit_ILI9341(s, dc, cs, rst) {}

  void orientar(uint8_t madctl) {
    sendCommand(ILI9341_MADCTL, &madctl, 1);   // orden 0x36 al controlador
    _width = W;                                 // ancho lógico
    _height = H;                                // alto lógico
  }
};

SPIClass spiTFT(HSPI);                                  // bus SPI de la pantalla
PantallaTFT tft(&spiTFT, TFT_DC, TFT_CS, TFT_RST);      // objeto pantalla
Preferences prefs;                                      // memoria permanente

uint8_t oriBase   = ORIENTACION_DEFECTO;   // orientación elegida
uint8_t modoColor = MODO_COLOR_DEFECTO;    // orden de color / inversión
bool    girado    = false;                 // ¿pantalla girada 180°?

// Aplica orientación + giro de 180° + orden de color + inversión.
void aplicarPantalla() {
  uint8_t m = oriBase ^ (girado ? 0xC0 : 0x00);   // invertir MX y MY = girar 180°
  if (modoColor & 1) m |= 0x08;                   // bit BGR: intercambia rojo y azul
  tft.orientar(m);
  tft.invertDisplay(modoColor & 2);
}

// ============================================================================
// 3. LUZ DE FONDO CON PWM (brillo de 0 a 255)
//    El núcleo ESP32 3.x cambió las funciones LEDC; aquí soportamos ambos.
// ============================================================================
void iniciarLuz() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(TFT_BL, 5000, 8);          // pin, 5 kHz, 8 bits (0-255)
#else
  ledcSetup(0, 5000, 8);                // canal 0, 5 kHz, 8 bits
  ledcAttachPin(TFT_BL, 0);
#endif
}

void fijarBrillo(int valor) {
  valor = constrain(valor, 0, 255);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(TFT_BL, valor);
#else
  ledcWrite(0, valor);
#endif
}

// Enciende y configura la pantalla. Llamar una vez al inicio de setup().
void iniciarPantalla() {
  prefs.begin("panel", false);                         // espacio "panel" en flash
  oriBase   = prefs.getUChar("ori", ORIENTACION_DEFECTO);
  modoColor = prefs.getUChar("col", MODO_COLOR_DEFECTO);
  girado    = prefs.getBool("gir", false);

  iniciarLuz();
  fijarBrillo(prefs.getUChar("bri", 255));

  spiTFT.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);  // asigna los pines al bus
  tft.begin(40000000);                                 // 40 MHz
  tft.setTextWrap(false);                              // sin saltos de línea automáticos
  aplicarPantalla();
  tft.fillScreen(ILI9341_BLACK);
}

// ============================================================================
// 4. LED RGB INTEGRADO (ánodo común: LOW enciende, HIGH apaga)
// ============================================================================
void iniciarLedRGB() {
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  digitalWrite(LED_R, HIGH);   // apagado
  digitalWrite(LED_G, HIGH);
  digitalWrite(LED_B, HIGH);
}

// ledRGB(true, false, false) = rojo; (true, true, false) = amarillo; etc.
void ledRGB(bool rojo, bool verde, bool azul) {
  digitalWrite(LED_R, rojo  ? LOW : HIGH);
  digitalWrite(LED_G, verde ? LOW : HIGH);
  digitalWrite(LED_B, azul  ? LOW : HIGH);
}

// ============================================================================
// 5. TEXTO
//    Las fuentes FreeFont colocan el cursor en la LÍNEA BASE del texto
//    (la línea sobre la que "se apoyan" las letras), no en la esquina.
// ============================================================================
// Paleta usada en todo el curso (formato RGB565: 5 bits rojo, 6 verde, 5 azul)
constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
const uint16_t C_FONDO   = rgb(14, 17, 24);
const uint16_t C_BARRA   = rgb(22, 27, 36);
const uint16_t C_SUP     = rgb(32, 38, 51);     // superficie de tarjetas
const uint16_t C_SUP2    = rgb(46, 54, 72);     // botones neutros
const uint16_t C_BORDE   = rgb(60, 70, 92);
const uint16_t C_TEXTO   = rgb(236, 240, 245);
const uint16_t C_TENUE   = rgb(135, 146, 165);
const uint16_t C_ACENTO  = rgb(0, 168, 255);
const uint16_t C_VERDE   = rgb(38, 194, 110);
const uint16_t C_ROJO    = rgb(232, 72, 72);
const uint16_t C_NARANJA = rgb(255, 152, 50);
const uint16_t C_MORADO  = rgb(150, 92, 220);

// Texto con la línea base en (x, base).
void texto(const char *t, int x, int base, uint16_t color, const GFXfont *fuente) {
  tft.setFont(fuente);
  tft.setTextSize(1);
  tft.setTextColor(color);
  tft.setCursor(x, base);
  tft.print(t);
}

// Texto centrado dentro del rectángulo (x, y, w, h).
void textoEnCaja(const char *t, int x, int y, int w, int h, uint16_t color, const GFXfont *fuente) {
  int16_t x1, y1;     // desplazamiento del dibujo respecto al cursor
  uint16_t tw, th;    // ancho y alto reales del texto
  tft.setFont(fuente);
  tft.setTextSize(1);
  tft.getTextBounds(t, 0, 0, &x1, &y1, &tw, &th);   // medir antes de dibujar
  tft.setTextColor(color);
  tft.setCursor(x + (w - tw) / 2 - x1, y + (h - th) / 2 - y1);
  tft.print(t);
}

// Texto alineado a la derecha: termina en xDer.
void textoDer(const char *t, int xDer, int base, uint16_t color, const GFXfont *fuente) {
  int16_t x1, y1;
  uint16_t tw, th;
  tft.setFont(fuente);
  tft.setTextSize(1);
  tft.getTextBounds(t, 0, 0, &x1, &y1, &tw, &th);
  tft.setTextColor(color);
  tft.setCursor(xDer - tw - x1, base);
  tft.print(t);
}

// ============================================================================
// 6. TÁCTIL Y CALIBRACIÓN (3 puntos)
//    El táctil entrega números "crudos" (0-4095) que no coinciden con los
//    píxeles. Calibrar = medir 3 puntos conocidos y calcular la conversión.
// ============================================================================
XPT2046_Touchscreen ts(T_CS, T_IRQ);

struct Calibracion {
  uint32_t magia;          // número de control: indica que los datos son válidos
  uint8_t  intercambiar;   // 1 si los ejes X e Y del táctil vienen cruzados
  uint8_t  girado;         // estado de "girado" cuando se calibró
  int16_t  a0, a1;         // lecturas crudas en x = 30 y x = 290
  int16_t  b0, b2;         // lecturas crudas en y = 30 y y = 210
};
Calibracion cal;
const uint32_t MAGIA_CAL = 0xCA1B0003;
bool hayCalibracion = false;

void iniciarTactil() {
  ts.begin(spiTFT);        // usa el mismo bus SPI que la pantalla
  ts.setRotation(1);
  hayCalibracion = prefs.getBytes("cal", &cal, sizeof(cal)) == sizeof(cal) && cal.magia == MAGIA_CAL;
}

// Lectura cruda: true si hay un dedo/lápiz tocando.
bool leerCrudo(int &rx, int &ry) {
  if (!ts.touched()) return false;
  TS_Point p = ts.getPoint();
  rx = p.x;
  ry = p.y;
  return true;
}

// Lectura en píxeles de pantalla (0-319, 0-239) usando la calibración.
bool leerToque(int &x, int &y) {
  int rx, ry;
  if (!hayCalibracion || !leerCrudo(rx, ry)) return false;
  int a = cal.intercambiar ? ry : rx;
  int b = cal.intercambiar ? rx : ry;
  x = 30 + (long)(a - cal.a0) * 260 / (cal.a1 - cal.a0);   // regla de tres
  y = 30 + (long)(b - cal.b0) * 180 / (cal.b2 - cal.b0);
  if (girado != (bool)cal.girado) { x = W - 1 - x; y = H - 1 - y; }
  x = constrain(x, 0, W - 1);
  y = constrain(y, 0, H - 1);
  return true;
}

void cruz(int x, int y, uint16_t c) {
  tft.drawFastHLine(x - 12, y, 25, c);
  tft.drawFastVLine(x, y - 12, 25, c);
  tft.drawCircle(x, y, 6, c);
}

// Espera a que se suelte el táctil (200 ms seguidos sin toque).
void esperarSoltar() {
  unsigned long t = millis();
  int rx, ry;
  while (millis() - t < 200) {
    if (leerCrudo(rx, ry)) t = millis();
    delay(5);
  }
}

// Espera un toque y promedia 12 lecturas para reducir el ruido.
void leerPromedio(int &rx, int &ry) {
  int x, y;
  while (!leerCrudo(x, y)) delay(5);
  delay(60);                               // deja que la presión se estabilice
  long sx = 0, sy = 0;
  int n = 0;
  while (n < 12) {
    if (leerCrudo(x, y)) { sx += x; sy += y; n++; }
    delay(8);
  }
  rx = sx / n;
  ry = sy / n;
}

// Calibración guiada: tocar 3 cruces. Detecta ejes cruzados o invertidos.
void calibrar() {
  const int px[3] = { 30, 290, 30 };
  const int py[3] = { 30, 30, 210 };
  while (true) {
    tft.fillScreen(C_FONDO);
    textoEnCaja("Calibracion del tactil", 0, 85, W, 30, C_TEXTO, &FreeSansBold12pt7b);
    textoEnCaja("Toca el centro de cada cruz", 0, 115, W, 25, C_TENUE, &FreeSans9pt7b);
    esperarSoltar();
    int rx[3], ry[3];
    for (int i = 0; i < 3; i++) {
      cruz(px[i], py[i], C_ACENTO);
      leerPromedio(rx[i], ry[i]);
      cruz(px[i], py[i], C_FONDO);
      tft.fillCircle(px[i], py[i], 6, C_VERDE);
      esperarSoltar();
    }
    // Si al movernos a la derecha cambió más la Y cruda, los ejes están cruzados.
    bool inter = abs(ry[1] - ry[0]) > abs(rx[1] - rx[0]);
    int a0 = inter ? ry[0] : rx[0], a1 = inter ? ry[1] : rx[1];
    int b0 = inter ? rx[0] : ry[0], b2 = inter ? rx[2] : ry[2];
    if (abs(a1 - a0) > 40 && abs(b2 - b0) > 40) {
      cal = { MAGIA_CAL, (uint8_t)inter, (uint8_t)girado,
              (int16_t)a0, (int16_t)a1, (int16_t)b0, (int16_t)b2 };
      prefs.putBytes("cal", &cal, sizeof(cal));
      hayCalibracion = true;
      tft.fillRect(0, 85, W, 60, C_FONDO);
      textoEnCaja("Calibracion guardada", 0, 100, W, 30, C_VERDE, &FreeSansBold12pt7b);
      delay(800);
      return;
    }
    textoEnCaja("Lectura invalida, repitiendo...", 0, 150, W, 25, C_ROJO, &FreeSans9pt7b);
    delay(1200);
  }
}

// Calibra solo si no hay una calibración guardada.
void calibrarSiHaceFalta() {
  if (!hayCalibracion) calibrar();
}

// ============================================================================
// 7. ASISTENTE DE PANTALLA (orientación y colores con el botón BOOT)
//    Pulsación corta = siguiente opción | pulsación larga (2 s) = guardar
// ============================================================================
int leerBoot() {                   // 0 = nada, 1 = corta, 2 = larga
  if (digitalRead(PIN_BOOT) == HIGH) return 0;
  unsigned long t = millis();
  while (digitalRead(PIN_BOOT) == LOW) delay(10);
  delay(40);                       // anti-rebote
  return (millis() - t >= 1500) ? 2 : 1;
}

int esperarBoot() {
  int p;
  while ((p = leerBoot()) == 0) delay(10);
  return p;
}

void instruccionesBoot(int y) {
  textoEnCaja("BOOT corto: siguiente opcion", 0, y, W, 20, C_TENUE, &FreeSans9pt7b);
  textoEnCaja("BOOT largo (2 s): guardar", 0, y + 20, W, 20, C_TENUE, &FreeSans9pt7b);
}

void pruebaOrientacion(int i) {
  tft.orientar(OPCIONES_ORIENTACION[i] | ((modoColor & 1) ? 0x08 : 0x00));
  tft.invertDisplay(modoColor & 2);
  tft.fillScreen(ILI9341_BLACK);
  tft.drawRect(0, 0, W, H, ILI9341_WHITE);          // marco: debe verse completo
  tft.drawRect(2, 2, W - 4, H - 4, ILI9341_WHITE);
  tft.fillRect(0, 0, 14, 14, ILI9341_RED);          // las 4 esquinas
  tft.fillRect(W - 14, 0, 14, 14, ILI9341_RED);
  tft.fillRect(0, H - 14, 14, 14, ILI9341_RED);
  tft.fillRect(W - 14, H - 14, 14, 14, ILI9341_RED);
  tft.fillTriangle(W / 2, 10, W / 2 - 12, 28, W / 2 + 12, 28, ILI9341_WHITE);
  tft.fillRect(W / 2 - 4, 28, 9, 12, ILI9341_WHITE);
  textoEnCaja("ARRIBA", 0, 42, W, 20, ILI9341_WHITE, &FreeSansBold9pt7b);
  char b[24];
  snprintf(b, sizeof(b), "Opcion %d de 8", i + 1);
  textoEnCaja(b, 0, 72, W, 34, C_ACENTO, &FreeSansBold18pt7b);
  textoEnCaja("Marco completo, letras derechas", 0, 112, W, 22, ILI9341_WHITE, &FreeSans9pt7b);
  textoEnCaja("y sin efecto espejo?", 0, 134, W, 22, ILI9341_WHITE, &FreeSans9pt7b);
  instruccionesBoot(176);
}

void pruebaColores() {
  aplicarPantalla();
  tft.fillScreen(ILI9341_BLACK);
  char b[24];
  snprintf(b, sizeof(b), "Colores: modo %d de 4", modoColor + 1);
  textoEnCaja(b, 0, 6, W, 28, ILI9341_WHITE, &FreeSansBold12pt7b);
  const uint16_t c[3] = { ILI9341_RED, ILI9341_GREEN, ILI9341_BLUE };
  const char *n[3] = { "ROJO", "VERDE", "AZUL" };
  for (int i = 0; i < 3; i++) {
    int x = 25 + i * 100;
    tft.fillRoundRect(x, 42, 70, 66, 8, c[i]);
    textoEnCaja(n[i], x - 15, 112, 100, 20, ILI9341_WHITE, &FreeSansBold9pt7b);
  }
  textoEnCaja("Fondo NEGRO, letras BLANCAS", 0, 140, W, 20, ILI9341_WHITE, &FreeSans9pt7b);
  textoEnCaja("y cada cuadro de su color?", 0, 160, W, 20, ILI9341_WHITE, &FreeSans9pt7b);
  instruccionesBoot(194);
}

// Recorre las opciones con BOOT y guarda la elegida en la memoria flash.
void asistentePantalla() {
  pinMode(PIN_BOOT, INPUT_PULLUP);
  girado = false;
  int i = 0;
  for (int k = 0; k < 8; k++) if (OPCIONES_ORIENTACION[k] == oriBase) i = k;
  while (true) {                       // Paso 1: orientación
    pruebaOrientacion(i);
    if (esperarBoot() == 2) break;
    i = (i + 1) % 8;
  }
  oriBase = OPCIONES_ORIENTACION[i];
  while (true) {                       // Paso 2: colores
    pruebaColores();
    if (esperarBoot() == 2) break;
    modoColor = (modoColor + 1) % 4;
  }
  prefs.putUChar("ori", oriBase);
  prefs.putUChar("col", modoColor);
  prefs.putBool("gir", girado);
  aplicarPantalla();
  tft.fillScreen(C_FONDO);
  textoEnCaja("Pantalla configurada", 0, 105, W, 30, C_VERDE, &FreeSansBold12pt7b);
  delay(1200);
}

// ============================================================================
// 8. BOTÓN SIMPLE (rectángulo con texto) - usado de la lección 9 en adelante
//    La lección 6 explica la versión completa (presionar/mantener/soltar).
// ============================================================================
struct BotonSimple {
  int16_t x, y, w, h;
  const char *texto;
  uint16_t color;
};

void dibujarBotonSimple(const BotonSimple &b, bool presionado) {
  tft.fillRoundRect(b.x, b.y, b.w, b.h, 8, presionado ? C_TEXTO : b.color);
  textoEnCaja(b.texto, b.x, b.y, b.w, b.h, presionado ? C_FONDO : C_TEXTO, &FreeSansBold9pt7b);
}

bool dentroDe(const BotonSimple &b, int x, int y) {
  return x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h;
}

// Mensaje corto en una franja inferior (útil para avisos)
void aviso(const char *t, uint16_t color) {
  tft.fillRect(0, H - 22, W, 22, C_BARRA);
  textoEnCaja(t, 0, H - 22, W, 22, color, &FreeSans9pt7b);
}
