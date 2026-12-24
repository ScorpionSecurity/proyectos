/*
  15 - Explorador de la microSD
  Lista los archivos de la raiz y abre imagenes (JPG, BMP, PNG) y textos (TXT).
  Usa la ranura de la propia pantalla: hay que soldar pines en el conector de 4 orificios.

  Pantalla      ESP32
  SD_CS ....... GPIO 22
  SD_MOSI ..... GPIO 13
  SD_MISO ..... GPIO 32
  SD_SCK ...... GPIO 14
  Va en un bus SPI separado (HSPI), asi no interfiere con la pantalla ni con el touch.
  Formato de la tarjeta: FAT32. Imagenes de 480 x 320 o menos; JPG normal (no progresivo).
*/
#include <SPI.h>
#include <SD.h>              // Debe ir ANTES de Interfaz40.h
#include "Interfaz40.h"

const int SD_CS = 22, SD_MOSI = 13, SD_MISO = 32, SD_SCK = 14;

Pantalla40 tft;
SPIClass spiSD(HSPI);

const int POR_PAGINA = 6, MAX_ARCHIVOS = 60;
String archivos[MAX_ARCHIVOS];
int total = 0, pagina = 0;
bool viendoArchivo = false;

const Boton ANTERIOR  = {10, 274, 140, 40, "Anterior", C_AZUL};
const Boton RELEER    = {170, 274, 140, 40, "Leer SD", C_VERDE};
const Boton SIGUIENTE = {330, 274, 140, 40, "Siguiente", C_AZUL};

void mostrarLista() {
  viendoArchivo = false;
  encabezado(tft, "Archivos en la microSD");
  tft.setFont(LETRA_CHICA);
  if (total == 0) textoEn(tft, "Sin archivos o sin tarjeta (FAT32)", 0, 130, 480, 40, C_ROJO, C_FONDO);
  for (int i = 0; i < POR_PAGINA && pagina * POR_PAGINA + i < total; i++) {
    tft.fillRoundRect(10, 44 + i * 37, 460, 33, 6, C_PANEL);
    tft.setTextDatum(middle_left);
    tft.setTextColor(C_TEXTO);
    tft.drawString(archivos[pagina * POR_PAGINA + i].c_str(), 24, 60 + i * 37);
  }
  ANTERIOR.dibujar(tft);
  RELEER.dibujar(tft);
  SIGUIENTE.dibujar(tft);
}

void leerTarjeta() {
  total = 0;
  pagina = 0;
  SD.end();
  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, spiSD, 10000000)) {
    Serial.println("No se encontro la microSD");
    return;
  }
  File raiz = SD.open("/");
  while (total < MAX_ARCHIVOS) {
    File f = raiz.openNextFile();
    if (!f) break;
    if (!f.isDirectory()) archivos[total++] = f.name();
    f.close();
  }
  raiz.close();
}

void abrir(const String &nombre) {
  String ruta = nombre.startsWith("/") ? nombre : "/" + nombre;
  String tipo = ruta;
  tipo.toLowerCase();
  tft.fillScreen(TFT_BLACK);
  if (tipo.endsWith(".jpg") || tipo.endsWith(".jpeg")) tft.drawJpgFile(SD, ruta.c_str(), 0, 0);
  else if (tipo.endsWith(".bmp")) tft.drawBmpFile(SD, ruta.c_str(), 0, 0);
  else if (tipo.endsWith(".png")) tft.drawPngFile(SD, ruta.c_str(), 0, 0);
  else if (tipo.endsWith(".txt")) {
    File f = SD.open(ruta.c_str());
    tft.setFont(&fonts::Font2);
    tft.setTextDatum(top_left);
    tft.setTextColor(C_TEXTO);
    tft.setCursor(0, 0);
    while (f.available() && tft.getCursorY() < tft.height() - 16) tft.print((char)f.read());
    f.close();
  } else {
    tft.setFont(LETRA_CHICA);
    textoEn(tft, "Tipo de archivo no compatible", 0, 140, 480, 40, C_ROJO, TFT_BLACK);
  }
  viendoArchivo = true;   // El siguiente toque regresa a la lista
}

void setup() {
  iniciarTodo(tft);
  leerTarjeta();
  mostrarLista();
}

void loop() {
  if (revisarCalibracion(tft)) mostrarLista();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (viendoArchivo) {
      mostrarLista();
    } else if (ANTERIOR.contiene(x, y)) {
      if (pagina > 0) { pagina--; mostrarLista(); }
    } else if (SIGUIENTE.contiene(x, y)) {
      if ((pagina + 1) * POR_PAGINA < total) { pagina++; mostrarLista(); }
    } else if (RELEER.contiene(x, y)) {
      leerTarjeta();
      mostrarLista();
    } else if (y >= 44) {
      int fila = (y - 44) / 37, i = pagina * POR_PAGINA + fila;
      if (fila < POR_PAGINA && i < total) abrir(archivos[i]);
    }
  }
  delay(10);
}
