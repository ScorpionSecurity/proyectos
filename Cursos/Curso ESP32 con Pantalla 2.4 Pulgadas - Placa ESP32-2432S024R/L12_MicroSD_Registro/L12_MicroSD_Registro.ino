/*
 ============================================================================
  LECCIÓN 12 - Tarjeta microSD: registrar datos en un archivo CSV
 ============================================================================
  Objetivo:
    Guardar lecturas de sensores en la microSD como un archivo CSV que se
    puede abrir en Excel, Google Sheets o Python, y volver a leerlo.

  Hardware:
    - Tarjeta microSD de hasta 32 GB formateada en FAT32.
    - Ranura TF de la placa (bus VSPI: CS=5, SCK=18, MISO=19, MOSI=23).
    - Opcional: DHT22 (lección 8) y potenciómetro en IO35 (lección 9).

  Qué hace:
    - Muestra el tipo y tamaño de la tarjeta.
    - Cada 2 s agrega una fila a /registro.csv:
          ms,luz_adc,io35_mv,temp_c,hum_pct
    - Botones: "Grabar/Pausar", "Leer" (muestra las últimas filas del
      archivo en pantalla) y "Borrar" (empieza un archivo nuevo).
    - El LED parpadea en azul cada vez que se escribe en la tarjeta.

  Conceptos:
    - Dos buses SPI: la pantalla usa HSPI y la microSD usa VSPI.
    - Sistema de archivos: abrir, escribir (FILE_APPEND), leer, borrar.
    - Formato CSV: una fila por medición, columnas separadas por comas.
    - Cerrar siempre el archivo (o hacer flush) para no perder datos si
      se desconecta la corriente.

  Librerías: SD y FS vienen incluidas en el núcleo ESP32. DHT sensor library.
  Archivos: L12_MicroSD_Registro.ino + placa.h
 ============================================================================
*/
#include "placa.h"
#include <SD.h>
#include <DHT.h>

SPIClass sdSPI(VSPI);                         // segundo bus SPI, solo para la SD
DHT dht(PIN_SENSOR_DIGITAL, DHT22);

const char *ARCHIVO = "/registro.csv";
const unsigned long INTERVALO_MS = 2000;

bool sdOk = false;
bool grabando = true;
unsigned long filas = 0;

BotonSimple bGrabar = {  10, 188, 96, 40, "Pausar", C_SUP2 };
BotonSimple bLeer   = { 112, 188, 96, 40, "Leer",   C_SUP2 };
BotonSimple bBorrar = { 214, 188, 96, 40, "Borrar", C_ROJO };

// ---------------------------------------------------------------------------
// microSD
// ---------------------------------------------------------------------------
bool iniciarSD() {
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, sdSPI, 10000000)) return false;   // 10 MHz
  return SD.cardType() != CARD_NONE;
}

// Crea el archivo con su encabezado si no existe
void prepararArchivo() {
  if (SD.exists(ARCHIVO)) return;
  File f = SD.open(ARCHIVO, FILE_WRITE);
  if (!f) return;
  f.println("ms,luz_adc,io35_mv,temp_c,hum_pct");
  f.close();
}

// Agrega una fila. Devuelve true si se escribió.
bool registrar() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  char fila[80];
  // Si el DHT22 no responde, dejamos la celda vacía (CSV la acepta)
  char ts[12] = "", hs[12] = "";
  if (!isnan(t)) snprintf(ts, sizeof(ts), "%.1f", t);
  if (!isnan(h)) snprintf(hs, sizeof(hs), "%.0f", h);
  snprintf(fila, sizeof(fila), "%lu,%d,%d,%s,%s",
           millis(), analogRead(PIN_LDR), analogReadMilliVolts(PIN_SENSOR_ANALOG), ts, hs);

  File f = SD.open(ARCHIVO, FILE_APPEND);   // abrir al final del archivo
  if (!f) return false;
  f.println(fila);
  f.close();                                // cerrar = los datos quedan guardados
  filas++;
  Serial.println(fila);
  return true;
}

// ---------------------------------------------------------------------------
// Interfaz
// ---------------------------------------------------------------------------
void dibujarEstado() {
  tft.fillRect(0, 36, W, 46, C_FONDO);
  char linea[48];
  if (!sdOk) {
    texto("Sin tarjeta microSD", 12, 58, C_ROJO, &FreeSansBold9pt7b);
    texto("Inserta una tarjeta FAT32 y presiona RESET", 12, 76, C_TENUE, &FreeSans9pt7b);
    return;
  }
  const char *tipo = SD.cardType() == CARD_SDHC ? "SDHC" : (SD.cardType() == CARD_SD ? "SD" : "MMC");
  snprintf(linea, sizeof(linea), "%s  %llu MB   %s", tipo, SD.cardSize() / (1024ULL * 1024ULL), ARCHIVO);
  texto(linea, 12, 56, C_TEXTO, &FreeSans9pt7b);
  snprintf(linea, sizeof(linea), "%s   filas: %lu", grabando ? "Grabando" : "En pausa", filas);
  texto(linea, 12, 76, grabando ? C_VERDE : C_NARANJA, &FreeSansBold9pt7b);
}

// Lee el archivo y muestra sus últimas 7 líneas
void mostrarUltimasFilas() {
  const int N = 7;
  String ultimas[N];
  int total = 0;
  File f = SD.open(ARCHIVO, FILE_READ);
  if (f) {
    while (f.available()) {
      String linea = f.readStringUntil('\n');
      ultimas[total % N] = linea;            // búfer circular (lección 10)
      total++;
    }
    f.close();
  }
  tft.fillRoundRect(10, 86, W - 20, 96, 8, C_SUP);
  tft.setFont(NULL);
  tft.setTextSize(1);
  tft.setTextColor(C_TEXTO);
  int desde = max(0, total - N);
  for (int i = desde; i < total; i++) {
    tft.setCursor(16, 92 + (i - desde) * 13);
    tft.print(ultimas[i % N].substring(0, 48));
  }
  if (total == 0) {
    tft.setCursor(16, 92);
    tft.print("(archivo vacio)");
  }
}

void dibujarBotones() {
  bGrabar.texto = grabando ? "Pausar" : "Grabar";
  dibujarBotonSimple(bGrabar, false);
  dibujarBotonSimple(bLeer, false);
  dibujarBotonSimple(bBorrar, false);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarLedRGB();
  iniciarTactil();
  calibrarSiHaceFalta();
  dht.begin();

  tft.fillScreen(C_FONDO);
  texto("Registro en microSD", 12, 26, C_TEXTO, &FreeSansBold12pt7b);

  sdOk = iniciarSD();
  if (sdOk) prepararArchivo();
  dibujarEstado();
  tft.fillRoundRect(10, 86, W - 20, 96, 8, C_SUP);
  dibujarBotones();
}

void loop() {
  static unsigned long tRegistro = 0;

  // --- Botones ---
  int x, y;
  if (leerToque(x, y)) {
    if (dentroDe(bGrabar, x, y)) {
      grabando = !grabando;
      dibujarBotones();
    } else if (dentroDe(bLeer, x, y) && sdOk) {
      dibujarBotonSimple(bLeer, true);
      mostrarUltimasFilas();
      dibujarBotonSimple(bLeer, false);
    } else if (dentroDe(bBorrar, x, y) && sdOk) {
      dibujarBotonSimple(bBorrar, true);
      SD.remove(ARCHIVO);                  // borrar y crear de nuevo con encabezado
      prepararArchivo();
      filas = 0;
      mostrarUltimasFilas();
      dibujarBotonSimple(bBorrar, false);
    }
    dibujarEstado();
    esperarSoltar();
  }

  // --- Registro periódico ---
  if (sdOk && grabando && millis() - tRegistro >= INTERVALO_MS) {
    tRegistro = millis();
    ledRGB(false, false, true);            // azul mientras escribe
    bool ok = registrar();
    ledRGB(false, false, false);
    if (!ok) aviso("Error al escribir en la tarjeta", C_ROJO);
    dibujarEstado();
  }
}

/*
  EJERCICIOS
  1. Abre registro.csv en una hoja de cálculo y haz una gráfica de luz_adc.
  2. Crea un archivo nuevo cada vez que se enciende: /registro_001.csv,
     /registro_002.csv... (usa SD.exists para encontrar el siguiente número).
  3. Cuando tengas WiFi (lección 13), cambia la columna "ms" por la fecha y
     hora reales.
*/
