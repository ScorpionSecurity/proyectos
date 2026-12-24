/*
  05 - Mezclador de color RGB
  Tres barras deslizables. El color se ve en pantalla y tambien en un LED RGB opcional.

  LED RGB de catodo comun (opcional, con resistencia de 220 ohms en cada color):
    Rojo -> GPIO 4    Verde -> GPIO 16    Azul -> GPIO 17    Comun -> GND
*/
#include "Interfaz40.h"

Pantalla40 tft;

const int PINES[3] = {4, 16, 17};
const uint16_t COLOR_BARRA[3] = {TFT_RED, TFT_GREEN, TFT_BLUE};
const char *LETRAS[3] = {"R", "G", "B"};
const int BX = 50, BW = 256, BH = 40;  // 256 pixeles = valores de 0 a 255
int valor[3] = {255, 120, 0};

int yBarra(int i) { return 65 + i * 85; }

void dibujarBarraColor(int i) {
  int y = yBarra(i);
  tft.fillRect(BX, y, valor[i], BH, COLOR_BARRA[i]);
  tft.fillRect(BX + valor[i], y, BW - valor[i], BH, C_PANEL);
  tft.fillRect(constrain(BX + valor[i] - 3, BX, BX + BW - 6), y, 6, BH, C_TEXTO);
}

void mostrarColor() {
  char texto[12];
  tft.fillRoundRect(335, 65, 125, 150, 10, tft.color565(valor[0], valor[1], valor[2]));
  tft.drawRoundRect(335, 65, 125, 150, 10, C_BORDE);
  snprintf(texto, sizeof(texto), "#%02X%02X%02X", valor[0], valor[1], valor[2]);
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, texto, 330, 235, 140, 40, C_TEXTO, C_FONDO);
  for (int i = 0; i < 3; i++) analogWrite(PINES[i], valor[i]);
}

void dibujarTodo() {
  encabezado(tft, "Mezclador RGB");
  for (int i = 0; i < 3; i++) {
    tft.setFont(LETRA_MEDIA);
    textoEn(tft, LETRAS[i], 10, yBarra(i), 35, BH, C_TEXTO, C_FONDO);
    dibujarBarraColor(i);
  }
  mostrarColor();
}

void setup() {
  iniciarTodo(tft);
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();

  int32_t x, y;
  if (tft.getTouch(&x, &y)) {  // Aqui si conviene leer todo el arrastre
    for (int i = 0; i < 3; i++) {
      if (y >= yBarra(i) - 15 && y < yBarra(i) + BH + 15 && x < BX + BW + 20) {
        int nuevo = constrain((int)x - BX, 0, 255);
        if (nuevo != valor[i]) {
          valor[i] = nuevo;
          dibujarBarraColor(i);
          mostrarColor();
        }
      }
    }
  }
  delay(15);
}
