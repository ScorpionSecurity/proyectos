/*
  23 - Rompebloques
  Desliza la pluma para mover la barra. Tienes 3 vidas y cada nivel es mas rapido.
*/
#include "Interfaz40.h"

Pantalla40 tft;

const int COLS = 10, FILAS = 5, BW = 48, BH = 18, BY = 50;
const int BARRA_W = 84, BARRA_H = 10, BARRA_Y = 300, R = 5;
const uint16_t COLOR_FILA[FILAS] = {C_ROJO, C_ACENTO, TFT_YELLOW, C_VERDE, C_AZUL};

bool bloque[FILAS][COLS];
int quedan, vidas, puntos, nivel;
float px, py, vx, vy;
int barraX = 198;
bool jugando = false;      // false = esperando un toque para lanzar

void mostrarMarcador() {
  char t[48];
  snprintf(t, sizeof(t), "Nivel %d   Puntos %d   Vidas %d", nivel, puntos, vidas);
  tft.setFont(LETRA_CHICA);
  textoEn(tft, t, 190, 2, 286, 28, C_ACENTO, C_PANEL);
}

void dibujarBloque(int f, int c) {
  tft.fillRect(c * BW + 1, BY + f * BH + 1, BW - 2, BH - 2, bloque[f][c] ? COLOR_FILA[f] : C_FONDO);
}

void aviso(const char *texto) {
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, texto, 60, 190, 360, 40, C_TEXTO, C_FONDO);
}

void prepararPelota(const char *texto) {
  jugando = false;
  tft.fillRect(0, 285, 480, 35, C_FONDO);
  tft.fillRect(barraX, BARRA_Y, BARRA_W, BARRA_H, C_TEXTO);
  aviso(texto);
}

void iniciarNivel(const char *texto) {
  encabezado(tft, "Rompebloques");
  quedan = FILAS * COLS;
  for (int f = 0; f < FILAS; f++)
    for (int c = 0; c < COLS; c++) { bloque[f][c] = true; dibujarBloque(f, c); }
  mostrarMarcador();
  prepararPelota(texto);
}

void nuevoJuego(const char *texto) {
  vidas = 3;
  puntos = 0;
  nivel = 1;
  iniciarNivel(texto);
}

void lanzar() {
  aviso("");
  px = barraX + BARRA_W / 2;
  py = BARRA_Y - R - 2;
  float v = 3.2 + nivel * 0.5;
  vx = v * 0.55;
  vy = -v * 0.83;
  jugando = true;
}

void moverBarra(int x) {
  int nueva = constrain(x - BARRA_W / 2, 0, 480 - BARRA_W);
  if (nueva == barraX) return;
  // Borra solo lo que ya no ocupa la barra: asi no parpadea
  if (nueva > barraX) tft.fillRect(barraX, BARRA_Y, min(nueva - barraX, BARRA_W), BARRA_H, C_FONDO);
  else tft.fillRect(max(nueva + BARRA_W, barraX), BARRA_Y, min(barraX - nueva, BARRA_W), BARRA_H, C_FONDO);
  barraX = nueva;
  tft.fillRect(barraX, BARRA_Y, BARRA_W, BARRA_H, C_TEXTO);
}

void moverPelota() {
  tft.fillCircle((int)px, (int)py, R, C_FONDO);
  px += vx;
  py += vy;
  if (px < R) { px = R; vx = fabsf(vx); }
  if (px > 479 - R) { px = 479 - R; vx = -fabsf(vx); }
  if (py < ALTO_TITULO + R + 1) { py = ALTO_TITULO + R + 1; vy = fabsf(vy); }

  // Rebote en la barra: el angulo depende de donde pega
  if (vy > 0 && py + R >= BARRA_Y && py < BARRA_Y + BARRA_H && px >= barraX - R && px <= barraX + BARRA_W + R) {
    float v = sqrtf(vx * vx + vy * vy);
    float d = constrain((px - barraX - BARRA_W / 2) / (BARRA_W / 2), -1.0f, 1.0f);
    vx = v * 0.8f * d;
    vy = -sqrtf(v * v - vx * vx);
    py = BARRA_Y - R - 1;
  }

  // Choque con un bloque
  int c = px / BW, f = ((int)py - BY) / BH;
  if (py >= BY && f < FILAS && c >= 0 && c < COLS && bloque[f][c]) {
    bloque[f][c] = false;
    dibujarBloque(f, c);
    vy = -vy;
    puntos += 10;
    quedan--;
    mostrarMarcador();
    if (quedan == 0) { nivel++; iniciarNivel("Siguiente nivel: toca"); return; }
  }

  if (py > 319) {
    vidas--;
    mostrarMarcador();
    if (vidas == 0) {
      aviso("Fin del juego");
      delay(2000);
      nuevoJuego("Toca para jugar otra vez");
    } else {
      prepararPelota("Toca para continuar");
    }
    return;
  }

  // Repara los bloques vecinos que la pelota haya borrado al pasar
  for (int ff = max(f - 1, 0); ff <= min(f + 1, FILAS - 1); ff++)
    for (int cc = max(c - 1, 0); cc <= min(c + 1, COLS - 1); cc++)
      if (bloque[ff][cc]) dibujarBloque(ff, cc);
  if (py + R >= BARRA_Y) tft.fillRect(barraX, BARRA_Y, BARRA_W, BARRA_H, C_TEXTO);
  tft.fillCircle((int)px, (int)py, R, TFT_WHITE);
}

void setup() {
  iniciarTodo(tft);
  nuevoJuego("Toca para empezar");
}

void loop() {
  if (revisarCalibracion(tft)) nuevoJuego("Toca para empezar");

  int32_t x, y;
  if (jugando) {
    if (tft.getTouch(&x, &y)) moverBarra(x);
    moverPelota();
  } else if (toqueNuevo(tft, x, y)) {
    lanzar();
  }
  delay(12);
}
