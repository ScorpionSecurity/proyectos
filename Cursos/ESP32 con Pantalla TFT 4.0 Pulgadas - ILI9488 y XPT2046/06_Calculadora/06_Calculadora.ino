/*
  06 - Calculadora tactil
  Hace las operaciones en el orden en que se teclean: 2 + 3 x 4 = 20
  Conexiones: ver Pantalla40.h
*/
#include "Interfaz40.h"

Pantalla40 tft;

const char *TECLAS[4][5] = {
  {"7", "8", "9", "/", "C"},
  {"4", "5", "6", "x", "<"},
  {"1", "2", "3", "-", "+/-"},
  {"0", ".", "=", "+", "%"},
};

String entrada = "0";     // Lo que se esta escribiendo
double acumulado = 0;
char operacion = 0;       // Operacion pendiente
bool empezarNumero = true;
bool hayError = false;

Boton tecla(int f, int c) {
  char t = TECLAS[f][c][0];
  bool esNumero = isdigit(t) || t == '.';
  uint16_t color = t == '=' ? C_VERDE : t == 'C' ? C_ROJO : esNumero ? C_PANEL : C_AZUL;
  return {8 + c * 94, 104 + f * 54, 88, 48, TECLAS[f][c], color};
}

void mostrarNumero() {
  tft.fillRoundRect(8, 44, 464, 52, 8, C_PANEL);
  tft.setFont(LETRA_GRANDE);
  tft.setTextDatum(middle_right);
  tft.setTextColor(hayError ? C_ROJO : C_TEXTO);
  tft.drawString(hayError ? "Error" : entrada.c_str(), 460, 70);
  if (operacion && !hayError) {
    char op[2] = {operacion, 0};
    tft.setFont(LETRA_MEDIA);
    tft.setTextDatum(middle_left);
    tft.setTextColor(C_ACENTO);
    tft.drawString(op, 20, 70);
  }
}

void ponerNumero(double n) {
  char texto[24];
  snprintf(texto, sizeof(texto), "%.9g", n);
  entrada = texto;
}

void calcular() {
  double b = atof(entrada.c_str());
  switch (operacion) {
    case '+': acumulado += b; break;
    case '-': acumulado -= b; break;
    case 'x': acumulado *= b; break;
    case '/':
      if (b == 0) { hayError = true; return; }
      acumulado /= b;
      break;
    default: acumulado = b;
  }
  ponerNumero(acumulado);
}

void reiniciar() {
  entrada = "0";
  acumulado = 0;
  operacion = 0;
  empezarNumero = true;
  hayError = false;
}

void presionar(const char *t) {
  char c = t[0];
  if (c == 'C' || hayError) {
    reiniciar();
  } else if (!strcmp(t, "+/-")) {
    ponerNumero(-atof(entrada.c_str()));
  } else if (c == '%') {
    ponerNumero(atof(entrada.c_str()) / 100);
  } else if (c == '<') {
    if (!empezarNumero) entrada.remove(entrada.length() - 1);
    if (entrada.length() == 0 || entrada == "-") { entrada = "0"; empezarNumero = true; }
  } else if (isdigit(c) || c == '.') {
    if (empezarNumero) { entrada = "0"; empezarNumero = false; }
    if (c == '.' && entrada.indexOf('.') >= 0) return;
    if (entrada == "0" && c != '.') entrada = "";
    if (entrada.length() < 12) entrada += c;
  } else {  // + - x / =
    if (!empezarNumero || !operacion || c == '=') calcular();
    operacion = (c == '=') ? 0 : c;
    empezarNumero = true;
  }
}

void dibujarTodo() {
  encabezado(tft, "Calculadora");
  for (int f = 0; f < 4; f++)
    for (int c = 0; c < 5; c++) tecla(f, c).dibujar(tft);
  mostrarNumero();
}

void setup() {
  iniciarTodo(tft);
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    for (int f = 0; f < 4; f++) {
      for (int c = 0; c < 5; c++) {
        Boton b = tecla(f, c);
        if (b.contiene(x, y)) {
          presionar(b.texto);
          mostrarNumero();
        }
      }
    }
  }
  delay(10);
}
