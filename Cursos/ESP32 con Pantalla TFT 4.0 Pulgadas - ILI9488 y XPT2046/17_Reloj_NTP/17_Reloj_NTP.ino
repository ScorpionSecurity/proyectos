/*
  17 - Reloj analogico y digital con hora de internet (NTP)
  Escribe tu red WiFi abajo. No subas tu clave real a GitHub.
*/
#include <time.h>
#include "Red40.h"

const char *WIFI_RED   = "TU_RED_WIFI";
const char *WIFI_CLAVE = "TU_CLAVE";
const char *ZONA = "CST6";   // Centro de Mexico, sin horario de verano

Pantalla40 tft;
LGFX_Sprite cara(&tft);
const int D = 230, C = D / 2;   // Diametro y centro del reloj
const char *DIAS[7] = {"Domingo", "Lunes", "Martes", "Miercoles", "Jueves", "Viernes", "Sabado"};
const char *MESES[12] = {"enero", "febrero", "marzo", "abril", "mayo", "junio", "julio",
                         "agosto", "septiembre", "octubre", "noviembre", "diciembre"};

// Paleta del sprite: con 4 bits por pixel se usan hasta 16 colores exactos y poca memoria
enum { P_FONDO, P_CARA, P_TEXTO, P_NARANJA, P_ROJO };
const uint16_t PALETA[] = {C_FONDO, C_PANEL, C_TEXTO, C_ACENTO, C_ROJO};

int segundoAnterior = -1;
int diaAnterior = -1;

void manecilla(float grados, int largo, int grueso, int color) {
  float a = radians(grados - 90);
  int dx = -sin(a) * grueso, dy = cos(a) * grueso;
  int px = C + cos(a) * largo, py = C + sin(a) * largo;
  cara.fillTriangle(C + dx, C + dy, C - dx, C - dy, px, py, color);
  cara.drawLine(C, C, px, py, color);
}

void dibujarReloj(int hora, int minuto, int segundo) {
  cara.fillScreen(P_FONDO);
  cara.fillCircle(C, C, C - 2, P_CARA);
  cara.drawCircle(C, C, C - 2, P_NARANJA);
  cara.drawCircle(C, C, C - 3, P_NARANJA);
  cara.setFont(LETRA_CHICA);
  cara.setTextDatum(middle_center);
  cara.setTextColor(P_TEXTO);
  for (int h = 1; h <= 12; h++) {
    float a = radians(h * 30 - 90);
    cara.drawNumber(h, C + cos(a) * (C - 20), C + sin(a) * (C - 20));
  }
  manecilla((hora % 12) * 30 + minuto * 0.5, 55, 5, P_TEXTO);
  manecilla(minuto * 6, 80, 4, P_TEXTO);
  manecilla(segundo * 6, 88, 1, P_ROJO);
  cara.fillCircle(C, C, 6, P_NARANJA);
  cara.pushSprite(12, 62);
}

void setup() {
  iniciarTodo(tft);
  conectarWiFi(tft, WIFI_RED, WIFI_CLAVE);
  configTzTime(ZONA, "pool.ntp.org", "time.google.com");
  cara.setColorDepth(4);
  if (!cara.createSprite(D, D)) Serial.println("No alcanzo la memoria para el sprite");
  for (int i = 0; i < 5; i++) cara.setPaletteColor(i, PALETA[i]);
  encabezado(tft, "Reloj por internet");
}

void loop() {
  if (revisarCalibracion(tft)) {
    encabezado(tft, "Reloj por internet");
    diaAnterior = -1;
  }
  struct tm t;
  if (!getLocalTime(&t, 500)) {
    tft.setFont(LETRA_CHICA);
    textoEn(tft, "Esperando la hora...", 250, 150, 225, 40, C_SUAVE, C_FONDO);
    delay(500);
    return;
  }
  if (t.tm_sec != segundoAnterior) {
    segundoAnterior = t.tm_sec;
    dibujarReloj(t.tm_hour, t.tm_min, t.tm_sec);
    if (t.tm_mday != diaAnterior) {
      diaAnterior = t.tm_mday;
      tft.fillRect(250, 100, 225, 180, C_FONDO);
    }
    char texto[30];
    snprintf(texto, sizeof(texto), "%02d:%02d", t.tm_hour, t.tm_min);
    tft.setFont(&fonts::Font7);
    tft.setTextDatum(middle_center);
    tft.setTextColor(C_TEXTO, C_FONDO);
    tft.drawString(texto, 362, 130);
    tft.setFont(LETRA_MEDIA);
    tft.drawString(DIAS[t.tm_wday], 362, 195);
    snprintf(texto, sizeof(texto), "%d de %s", t.tm_mday, MESES[t.tm_mon]);
    tft.setFont(LETRA_CHICA);
    tft.drawString(texto, 362, 228);
    tft.drawNumber(t.tm_year + 1900, 362, 254);
  }
  delay(50);
}
