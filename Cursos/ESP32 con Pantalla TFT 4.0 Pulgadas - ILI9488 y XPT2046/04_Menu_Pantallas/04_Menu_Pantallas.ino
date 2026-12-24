/*
  04 - Menu con varias pantallas
  Un menu principal, cuatro pantallas y un boton para volver.
  Conexiones: ver Pantalla40.h
*/
#include "Interfaz40.h"

Pantalla40 tft;

enum { MENU, ESTADO, COLORES, BRILLO, ACERCA };
int pantalla = MENU;
int brillo = 200;

const Boton OPCIONES[4] = {
  {20,  56, 210, 115, "Estado",  C_AZUL},
  {250, 56, 210, 115, "Colores", C_VERDE},
  {20, 188, 210, 115, "Brillo",  C_ACENTO},
  {250, 188, 210, 115, "Acerca", C_ROJO},
};
const Boton VOLVER = {370, 262, 95, 44, "Menu", C_PANEL};
const Boton MENOS  = {40, 130, 80, 80, "-", C_AZUL};
const Boton MAS    = {360, 130, 80, 80, "+", C_AZUL};

void mostrarBrillo() {
  tft.fillRect(140, 155, 200, 30, C_PANEL);
  tft.fillRect(140, 155, brillo * 200 / 255, 30, C_ACENTO);
}

void linea(const char *texto, int y) {
  tft.setFont(LETRA_CHICA);
  tft.setTextDatum(middle_left);
  tft.setTextColor(C_TEXTO);
  tft.drawString(texto, 30, y);
}

void mostrar(int nueva) {
  pantalla = nueva;
  char texto[60];
  switch (pantalla) {
    case MENU:
      encabezado(tft, "Menu principal");
      for (const Boton &b : OPCIONES) b.dibujar(tft);
      return;  // El menu no lleva boton de volver
    case ESTADO:
      encabezado(tft, "Estado");
      snprintf(texto, sizeof(texto), "Encendido hace %lu segundos", (unsigned long)(millis() / 1000));
      linea(texto, 80);
      snprintf(texto, sizeof(texto), "Memoria libre: %lu KB", (unsigned long)(ESP.getFreeHeap() / 1024));
      linea(texto, 115);
      break;
    case COLORES:
      encabezado(tft, "Colores");
      for (int i = 0; i < 440; i++) {
        tft.drawFastVLine(20 + i, 60, 180, tft.color565(i * 255 / 440, 255 - abs(i - 220) * 255 / 220, 255 - i * 255 / 440));
      }
      break;
    case BRILLO:
      encabezado(tft, "Brillo");
      MENOS.dibujar(tft);
      MAS.dibujar(tft);
      mostrarBrillo();
      break;
    case ACERCA:
      encabezado(tft, "Acerca de");
      linea("Aprendamos con Scorpion Security", 80);
      linea("Pantalla TFT de 4.0 pulgadas + ESP32", 115);
      linea("YouTube: @AprendamosconScorpionSecurity", 150);
      break;
  }
  VOLVER.dibujar(tft);
}

void setup() {
  iniciarTodo(tft);
  mostrar(MENU);
}

void loop() {
  if (revisarCalibracion(tft)) mostrar(pantalla);

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (pantalla == MENU) {
      for (int i = 0; i < 4; i++) {
        if (OPCIONES[i].contiene(x, y)) { mostrar(ESTADO + i); break; }
      }
    } else if (VOLVER.contiene(x, y)) {
      mostrar(MENU);
    } else if (pantalla == BRILLO && (MENOS.contiene(x, y) || MAS.contiene(x, y))) {
      brillo = constrain(brillo + (MAS.contiene(x, y) ? 25 : -25), 30, 255);
      tft.setBrightness(brillo);
      mostrarBrillo();
    }
  }
  delay(10);
}
