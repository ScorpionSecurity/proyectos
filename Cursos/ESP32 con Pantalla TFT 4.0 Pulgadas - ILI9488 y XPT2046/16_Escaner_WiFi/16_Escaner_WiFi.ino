/*
  16 - Escaner de redes WiFi
  Muestra las 8 redes con mejor senal, su canal y si tienen clave.
  Solo busca redes: no se conecta a ninguna. El ESP32 ve redes de 2.4 GHz.
*/
#include <WiFi.h>
#include "Interfaz40.h"

Pantalla40 tft;
const Boton BUSCAR = {350, 276, 120, 38, "Buscar", C_VERDE};

void barras(int x, int y, int rssi) {
  int nivel = rssi > -55 ? 4 : rssi > -67 ? 3 : rssi > -78 ? 2 : 1;
  for (int i = 0; i < 4; i++) {
    int h = 5 + i * 5;
    tft.fillRect(x + i * 8, y + 20 - h, 6, h, i < nivel ? C_VERDE : C_BORDE);
  }
}

void escanear() {
  encabezado(tft, "Redes WiFi cercanas");
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, "Buscando...", 0, 130, 480, 40, C_SUAVE, C_FONDO);
  int n = WiFi.scanNetworks();   // Tarda unos segundos
  textoEn(tft, n > 0 ? "" : "No se encontraron redes", 0, 130, 480, 40, C_ROJO, C_FONDO);

  for (int i = 0; i < n && i < 8; i++) {
    int y = 42 + i * 29;
    char dato[30];
    tft.fillRect(8, y, 464, 27, C_PANEL);
    tft.setFont(LETRA_CHICA);
    tft.setTextDatum(middle_left);
    tft.setTextColor(C_TEXTO);
    String nombre = WiFi.SSID(i);
    if (nombre.length() == 0) nombre = "(red oculta)";
    tft.drawString(nombre.substring(0, 22).c_str(), 16, y + 13);
    snprintf(dato, sizeof(dato), "Canal %d  %s", (int)WiFi.channel(i),
             WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "Abierta" : "Clave");
    tft.setTextColor(C_SUAVE);
    tft.drawString(dato, 280, y + 13);
    barras(434, y + 3, WiFi.RSSI(i));
  }
  char texto[30];
  snprintf(texto, sizeof(texto), "%d redes", max(n, 0));
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, texto, 8, 276, 160, 38, C_ACENTO, C_FONDO);
  BUSCAR.dibujar(tft);
  WiFi.scanDelete();
}

void setup() {
  iniciarTodo(tft);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  escanear();
}

void loop() {
  int32_t x, y;
  if (revisarCalibracion(tft) || (toqueNuevo(tft, x, y) && BUSCAR.contiene(x, y))) escanear();
  delay(10);
}
