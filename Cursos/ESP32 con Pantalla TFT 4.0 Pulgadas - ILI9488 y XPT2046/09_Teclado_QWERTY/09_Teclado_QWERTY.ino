/*
  09 - Teclado completo en pantalla
  Escribe texto y envialo al monitor serie. Reutilizalo para pedir nombres, claves, etc.
  Tecla ^ = mayusculas, < = borrar.
*/
#include "Interfaz40.h"

Pantalla40 tft;

const char *FILAS[4] = {"1234567890", "qwertyuiop", "asdfghjkl<", "^zxcvbnm.@"};
const Boton ESPACIO = {4, 276, 330, 40, "espacio", C_PANEL};
const Boton ENVIAR  = {340, 276, 136, 40, "Enviar", C_VERDE};
const int AT = 47, HT = 42;   // Ancho y alto de cada tecla
const int MAX_LETRAS = 60;

String texto = "";
bool mayusculas = false;

void dibujarTecla(int f, int c) {
  char letra = FILAS[f][c];
  int x = 5 + c * AT, y = 104 + f * HT;
  uint16_t color = letra == '<' ? C_ROJO : letra == '^' ? (mayusculas ? C_ACENTO : C_AZUL) : C_PANEL;
  char t[2] = {(char)(mayusculas ? toupper(letra) : letra), 0};
  tft.fillRoundRect(x, y, AT - 3, HT - 4, 6, color);
  tft.setFont(LETRA_MEDIA);
  tft.setTextDatum(middle_center);
  tft.setTextColor(C_TEXTO);
  tft.drawString(t, x + AT / 2 - 1, y + HT / 2 - 2);
}

void mostrarTexto() {
  tft.fillRoundRect(4, 42, 472, 56, 6, C_TEXTO);
  tft.setFont(LETRA_CHICA);
  tft.setTextDatum(middle_left);
  tft.setTextColor(C_FONDO);
  // Dos renglones de 30 letras
  tft.drawString(texto.substring(0, 30).c_str(), 14, 58);
  if (texto.length() > 30) tft.drawString(texto.substring(30).c_str(), 14, 82);
}

void dibujarTeclado() {
  for (int f = 0; f < 4; f++)
    for (int c = 0; c < 10; c++) dibujarTecla(f, c);
}

void dibujarTodo() {
  encabezado(tft, "Teclado QWERTY");
  dibujarTeclado();
  ESPACIO.dibujar(tft);
  ENVIAR.dibujar(tft);
  mostrarTexto();
}

void setup() {
  iniciarTodo(tft);
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    int f = (y - 104) / HT, c = (x - 5) / AT;
    if (ENVIAR.contiene(x, y)) {
      Serial.printf("Texto enviado: %s\n", texto.c_str());
      texto = "";
    } else if (ESPACIO.contiene(x, y)) {
      if (texto.length() < MAX_LETRAS) texto += ' ';
    } else if (y >= 104 && f < 4 && x >= 5 && c < 10) {
      char letra = FILAS[f][c];
      if (letra == '<') {
        if (texto.length()) texto.remove(texto.length() - 1);
      } else if (letra == '^') {
        mayusculas = !mayusculas;
        dibujarTeclado();
      } else if (texto.length() < MAX_LETRAS) {
        texto += (char)(mayusculas ? toupper(letra) : letra);
      }
    }
    mostrarTexto();
  }
  delay(10);
}
