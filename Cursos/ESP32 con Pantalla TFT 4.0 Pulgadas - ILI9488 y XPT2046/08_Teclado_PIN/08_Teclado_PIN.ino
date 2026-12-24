/*
  08 - Control de acceso con PIN
  Con el PIN correcto activa el GPIO 4 durante 3 segundos (relevador de una chapa).
  Tras 3 errores se bloquea 10 segundos. Es un ejemplo didactico:
  cambia el PIN antes de usarlo y no publiques tu PIN real.
*/
#include "Interfaz40.h"

Pantalla40 tft;

const char *PIN_CORRECTO = "1234";   // <-- CAMBIALO (4 digitos)
const int PIN_CHAPA = 4;
const char *TECLAS[12] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "<", "0", "OK"};

String escrito = "";
int errores = 0;

Boton tecla(int i) {
  uint16_t color = i == 11 ? C_VERDE : i == 9 ? C_ROJO : C_PANEL;
  return {230 + (i % 3) * 82, 46 + (i / 3) * 68, 76, 62, TECLAS[i], color};
}

void mostrarPuntos() {
  tft.fillRect(10, 110, 210, 40, C_FONDO);
  for (int i = 0; i < 4; i++) {
    if (i < (int)escrito.length()) tft.fillCircle(50 + i * 42, 130, 12, C_ACENTO);
    else tft.drawCircle(50 + i * 42, 130, 12, C_SUAVE);
  }
}

void mensaje(const char *texto, uint16_t color) {
  tft.setFont(LETRA_CHICA);
  textoEn(tft, texto, 5, 190, 220, 40, color, C_FONDO);
}

void dibujarTodo() {
  encabezado(tft, "Control de acceso");
  for (int i = 0; i < 12; i++) tecla(i).dibujar(tft);
  mostrarPuntos();
  mensaje("Escribe tu PIN", C_SUAVE);
}

void revisarPin() {
  if (escrito == PIN_CORRECTO) {
    errores = 0;
    mensaje("ACCESO CORRECTO", C_VERDE);
    digitalWrite(PIN_CHAPA, HIGH);
    delay(3000);
    digitalWrite(PIN_CHAPA, LOW);
  } else if (++errores >= 3) {
    for (int s = 10; s > 0; s--) {
      char texto[32];
      snprintf(texto, sizeof(texto), "Bloqueado: %d s", s);
      mensaje(texto, C_ROJO);
      delay(1000);
    }
    errores = 0;
  } else {
    mensaje("PIN incorrecto", C_ROJO);
    delay(1000);
  }
  escrito = "";
  mostrarPuntos();
  mensaje("Escribe tu PIN", C_SUAVE);
}

void setup() {
  pinMode(PIN_CHAPA, OUTPUT);
  digitalWrite(PIN_CHAPA, LOW);
  iniciarTodo(tft);
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (toqueNuevo(tft, x, y)) {
    for (int i = 0; i < 12; i++) {
      if (!tecla(i).contiene(x, y)) continue;
      if (i == 9) { if (escrito.length()) escrito.remove(escrito.length() - 1); }
      else if (i == 11) { if (escrito.length()) revisarPin(); }
      else if (escrito.length() < 4) escrito += TECLAS[i];
      mostrarPuntos();
      break;
    }
  }
  delay(10);
}
