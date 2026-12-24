/*
  07 - Cronometro y temporizador
  Usa millis() en lugar de delay(), asi la pantalla siempre responde.
  Al terminar el temporizador se enciende el GPIO 2 (LED de la placa o un buzzer activo).
*/
#include "Interfaz40.h"

Pantalla40 tft;

const int PIN_AVISO = 2;
const Boton MODO_C  = {10, 46, 225, 44, "Cronometro", C_AZUL};
const Boton MODO_T  = {245, 46, 225, 44, "Temporizador", C_AZUL};
const Boton INICIAR = {10, 256, 225, 54, "Iniciar", C_VERDE};
const Boton PAUSAR  = {10, 256, 225, 54, "Pausar", C_ACENTO};
const Boton CERO    = {245, 256, 225, 54, "Reiniciar", C_ROJO};
const Boton MENOS1  = {90, 200, 140, 44, "- 1 min", C_PANEL};
const Boton MAS1    = {250, 200, 140, 44, "+ 1 min", C_PANEL};

bool modoTemporizador = false;
bool corriendo = false;
bool terminado = false;
uint32_t inicio = 0;        // millis() cuando se presiono Iniciar
uint32_t guardado = 0;      // Tiempo acumulado antes de la ultima pausa
uint32_t duracion = 60000;  // Temporizador: 1 minuto
char tiempoAnterior[16] = "";  // Para redibujar solo cuando cambia

uint32_t transcurrido() { return guardado + (corriendo ? millis() - inicio : 0); }

void mostrarTiempo() {
  uint32_t t = transcurrido();
  if (modoTemporizador) t = t >= duracion ? 0 : duracion - t;
  char texto[16];
  snprintf(texto, sizeof(texto), "%02lu:%02lu.%lu", (unsigned long)(t / 60000 % 100),
           (unsigned long)(t / 1000 % 60), (unsigned long)(t / 100 % 10));
  if (!strcmp(texto, tiempoAnterior)) return;
  strcpy(tiempoAnterior, texto);
  tft.setFont(&fonts::Font7);
  tft.setTextSize(1.6);
  tft.setTextDatum(middle_center);
  tft.setTextColor(terminado ? C_ROJO : C_TEXTO, C_FONDO);  // Con fondo no parpadea
  tft.drawString(texto, 240, 145);
  tft.setTextSize(1);
}

void dibujarBotones() {
  (corriendo ? PAUSAR : INICIAR).dibujar(tft);
  CERO.dibujar(tft);
}

void dibujarTodo() {
  encabezado(tft, "Cronometro y temporizador");
  MODO_C.dibujar(tft, !modoTemporizador);
  MODO_T.dibujar(tft, modoTemporizador);
  if (modoTemporizador) { MENOS1.dibujar(tft); MAS1.dibujar(tft); }
  dibujarBotones();
  tiempoAnterior[0] = 0;
  mostrarTiempo();
}

void reiniciar() {
  corriendo = false;
  terminado = false;
  guardado = 0;
  digitalWrite(PIN_AVISO, LOW);
}

void setup() {
  pinMode(PIN_AVISO, OUTPUT);
  iniciarTodo(tft);
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    if (MODO_C.contiene(x, y) || MODO_T.contiene(x, y)) {
      reiniciar();
      modoTemporizador = MODO_T.contiene(x, y);
      dibujarTodo();
    } else if (INICIAR.contiene(x, y) && !terminado) {
      if (corriendo) guardado = transcurrido();
      else inicio = millis();
      corriendo = !corriendo;
      dibujarBotones();
    } else if (CERO.contiene(x, y)) {
      reiniciar();
      dibujarTodo();
    } else if (modoTemporizador && !corriendo && (MENOS1.contiene(x, y) || MAS1.contiene(x, y))) {
      reiniciar();
      if (MAS1.contiene(x, y) && duracion < 99 * 60000UL) duracion += 60000;
      if (MENOS1.contiene(x, y) && duracion > 60000) duracion -= 60000;
      dibujarTodo();
    }
  }

  if (modoTemporizador && corriendo && transcurrido() >= duracion) {
    guardado = duracion;
    corriendo = false;
    terminado = true;
    digitalWrite(PIN_AVISO, HIGH);
    tiempoAnterior[0] = 0;
    dibujarBotones();
  }
  mostrarTiempo();
  delay(10);
}
