/*
  21 - Juego del gato contra el ESP32
  Tu eres la X. El ESP32 revisa todas las jugadas posibles (algoritmo minimax),
  asi que lo mejor que puedes lograr es un empate. Pon FACIL en true para poder ganar.
*/
#include "Interfaz40.h"

Pantalla40 tft;

const bool FACIL = false;
const int X0 = 20, Y0 = 48, CELDA = 86;
const Boton NUEVO = {315, 250, 150, 54, "Nuevo", C_VERDE};
char tablero[9];
int ganadas = 0, perdidas = 0, empates = 0;
bool terminado = false;

// 'X' u 'O' = gano, '=' = empate, 0 = sigue el juego
char ganador() {
  static const int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
  for (auto &l : L)
    if (tablero[l[0]] && tablero[l[0]] == tablero[l[1]] && tablero[l[1]] == tablero[l[2]]) return tablero[l[0]];
  for (char c : tablero) if (!c) return 0;
  return '=';
}

int minimax(char turno) {
  char g = ganador();
  if (g) return g == 'O' ? 1 : g == 'X' ? -1 : 0;
  int mejor = turno == 'O' ? -2 : 2;
  for (int i = 0; i < 9; i++) {
    if (tablero[i]) continue;
    tablero[i] = turno;
    int v = minimax(turno == 'O' ? 'X' : 'O');
    tablero[i] = 0;
    mejor = turno == 'O' ? max(mejor, v) : min(mejor, v);
  }
  return mejor;
}

int jugadaESP32() {
  if (FACIL) {
    int i;
    do { i = random(9); } while (tablero[i]);
    return i;
  }
  int mejor = -2, casilla = 0;
  for (int i = 0; i < 9; i++) {
    if (tablero[i]) continue;
    tablero[i] = 'O';
    int v = minimax('X');
    tablero[i] = 0;
    if (v > mejor) { mejor = v; casilla = i; }
  }
  return casilla;
}

void dibujarFicha(int i) {
  int cx = X0 + (i % 3) * CELDA + CELDA / 2, cy = Y0 + (i / 3) * CELDA + CELDA / 2;
  if (tablero[i] == 'X') {
    for (int d = -3; d <= 3; d++) {
      tft.drawLine(cx - 24 + d, cy - 24, cx + 24 + d, cy + 24, C_ACENTO);
      tft.drawLine(cx + 24 + d, cy - 24, cx - 24 + d, cy + 24, C_ACENTO);
    }
  } else if (tablero[i] == 'O') {
    tft.fillCircle(cx, cy, 28, C_AZUL);
    tft.fillCircle(cx, cy, 20, C_FONDO);
  }
}

void renglon(const char *nombre, int valor, int y) {
  char t[30];
  snprintf(t, sizeof(t), "%s: %d", nombre, valor);
  tft.setFont(LETRA_CHICA);
  textoEn(tft, t, 295, y, 180, 28, C_TEXTO, C_FONDO);
}

void mostrarTexto(const char *estado, uint16_t color) {
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, estado, 295, 50, 180, 40, color, C_FONDO);
  renglon("Tu", ganadas, 105);
  renglon("ESP32", perdidas, 140);
  renglon("Empates", empates, 175);
}

void dibujarTodo() {
  encabezado(tft, "Gato");
  for (int i = 1; i < 3; i++) {
    tft.fillRect(X0 + i * CELDA - 2, Y0, 4, CELDA * 3, C_SUAVE);
    tft.fillRect(X0, Y0 + i * CELDA - 2, CELDA * 3, 4, C_SUAVE);
  }
  for (int i = 0; i < 9; i++) dibujarFicha(i);
  NUEVO.dibujar(tft);
  mostrarTexto(terminado ? "Fin del juego" : "Tu turno", C_VERDE);
}

void nuevoJuego() {
  memset(tablero, 0, sizeof(tablero));
  terminado = false;
  dibujarTodo();
}

bool revisarFin() {
  char g = ganador();
  if (!g) return false;
  terminado = true;
  if (g == 'X') { ganadas++; mostrarTexto("Ganaste!", C_VERDE); }
  else if (g == 'O') { perdidas++; mostrarTexto("Gano ESP32", C_ROJO); }
  else { empates++; mostrarTexto("Empate", C_ACENTO); }
  return true;
}

void setup() {
  iniciarTodo(tft);
  nuevoJuego();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (NUEVO.contiene(x, y)) {
      nuevoJuego();
    } else if (!terminado && x >= X0 && x < X0 + 3 * CELDA && y >= Y0 && y < Y0 + 3 * CELDA) {
      int i = (y - Y0) / CELDA * 3 + (x - X0) / CELDA;
      if (!tablero[i]) {
        tablero[i] = 'X';
        dibujarFicha(i);
        if (!revisarFin()) {
          int j = jugadaESP32();
          tablero[j] = 'O';
          dibujarFicha(j);
          revisarFin();
        }
      }
    }
  }
  delay(10);
}
