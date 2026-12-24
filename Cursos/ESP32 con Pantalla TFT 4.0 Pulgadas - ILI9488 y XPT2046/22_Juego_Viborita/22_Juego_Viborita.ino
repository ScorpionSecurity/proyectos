/*
  22 - Viborita
  Usa las flechas de la derecha. Cada manzana suma un punto y acelera el juego.
  El record se guarda aunque apagues el ESP32.
*/
#include "Interfaz40.h"

Pantalla40 tft;
Preferences guardado;

const int TAM = 16, COLS = 20, FILAS = 17, X0 = 4, Y0 = 42;
const Boton ARRIBA  = {375, 105, 60, 56, "^", C_AZUL};
const Boton IZQ     = {338, 166, 60, 56, "<", C_AZUL};
const Boton DER     = {412, 166, 60, 56, ">", C_AZUL};
const Boton ABAJO   = {375, 227, 60, 56, "v", C_AZUL};

int16_t cx[COLS * FILAS], cy[COLS * FILAS];   // cx[0], cy[0] = cabeza
int largo, dx, dy, sigDx, sigDy, manzanaX, manzanaY, puntos, record = 0;
bool vivo = false;
uint32_t ultimoPaso = 0;

void cuadro(int x, int y, uint16_t color) {
  tft.fillRect(X0 + x * TAM, Y0 + y * TAM, TAM - 1, TAM - 1, color);
}

bool ocupado(int x, int y, int hasta) {
  for (int i = 0; i < hasta; i++) if (cx[i] == x && cy[i] == y) return true;
  return false;
}

void nuevaManzana() {
  do {
    manzanaX = random(COLS);
    manzanaY = random(FILAS);
  } while (ocupado(manzanaX, manzanaY, largo));
  cuadro(manzanaX, manzanaY, C_ROJO);
}

void mostrarPuntos() {
  char t[24];
  tft.setFont(LETRA_CHICA);
  snprintf(t, sizeof(t), "Puntos: %d", puntos);
  textoEn(tft, t, 332, 42, 146, 26, C_TEXTO, C_FONDO);
  snprintf(t, sizeof(t), "Record: %d", record);
  textoEn(tft, t, 332, 70, 146, 26, C_ACENTO, C_FONDO);
}

void nuevoJuego() {
  encabezado(tft, "Viborita");
  tft.fillRect(X0, Y0, COLS * TAM, FILAS * TAM, TFT_BLACK);
  tft.drawRect(X0 - 1, Y0 - 1, COLS * TAM + 2, FILAS * TAM + 2, C_BORDE);
  ARRIBA.dibujar(tft);
  IZQ.dibujar(tft);
  DER.dibujar(tft);
  ABAJO.dibujar(tft);
  largo = 4;
  for (int i = 0; i < largo; i++) {
    cx[i] = 8 - i;
    cy[i] = 8;
    cuadro(cx[i], cy[i], C_VERDE);
  }
  dx = sigDx = 1;
  dy = sigDy = 0;
  puntos = 0;
  vivo = true;
  nuevaManzana();
  mostrarPuntos();
}

void terminar() {
  vivo = false;
  if (puntos > record) {
    record = puntos;
    guardado.putInt("record", record);
  }
  mostrarPuntos();
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, "Fin del juego", 44, 140, 240, 34, C_ROJO, C_PANEL);
  tft.setFont(LETRA_CHICA);
  textoEn(tft, "Toca aqui para jugar", 44, 174, 240, 30, C_TEXTO, C_PANEL);
}

void avanzar() {
  dx = sigDx;
  dy = sigDy;
  int nx = cx[0] + dx, ny = cy[0] + dy;
  // La cola se mueve en este paso, por eso no se revisa el ultimo cuadro
  if (nx < 0 || ny < 0 || nx >= COLS || ny >= FILAS || ocupado(nx, ny, largo - 1)) {
    terminar();
    return;
  }
  bool come = nx == manzanaX && ny == manzanaY;
  if (come) largo++;
  else cuadro(cx[largo - 1], cy[largo - 1], TFT_BLACK);
  for (int i = largo - 1; i > 0; i--) { cx[i] = cx[i - 1]; cy[i] = cy[i - 1]; }
  cx[0] = nx;
  cy[0] = ny;
  cuadro(cx[1], cy[1], C_VERDE);
  cuadro(nx, ny, C_ACENTO);
  if (come) {
    puntos++;
    mostrarPuntos();
    if (largo >= COLS * FILAS) terminar();   // Lleno el tablero
    else nuevaManzana();
  }
}

void setup() {
  iniciarTodo(tft);
  guardado.begin("viborita", false);
  record = guardado.getInt("record", 0);
  randomSeed(micros());   // El momento en que arranca cambia cada partida
  nuevoJuego();
}

void loop() {
  if (revisarCalibracion(tft)) nuevoJuego();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (!vivo) {
      if (x < 330) nuevoJuego();
    } else {   // No se permite girar 180 grados
      if (ARRIBA.contiene(x, y) && dy == 0) { sigDx = 0; sigDy = -1; }
      if (ABAJO.contiene(x, y) && dy == 0)  { sigDx = 0; sigDy = 1; }
      if (IZQ.contiene(x, y) && dx == 0)    { sigDx = -1; sigDy = 0; }
      if (DER.contiene(x, y) && dx == 0)    { sigDx = 1; sigDy = 0; }
    }
  }
  if (vivo && millis() - ultimoPaso >= (uint32_t)max(90, 260 - puntos * 8)) {
    ultimoPaso = millis();
    avanzar();
  }
  delay(5);
}
