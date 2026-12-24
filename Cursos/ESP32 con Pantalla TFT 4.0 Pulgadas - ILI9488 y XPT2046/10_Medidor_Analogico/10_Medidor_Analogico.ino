/*
  10 - Medidor de aguja
  Lee un potenciometro o cualquier sensor analogico de 0 a 3.3 V.

  Potenciometro de 10k:
    Extremo 1 -> 3V3    Centro -> GPIO 34    Extremo 2 -> GND
  IMPORTANTE: el GPIO 34 no soporta mas de 3.3 V.
*/
#include "Interfaz40.h"

Pantalla40 tft;
LGFX_Sprite lienzo(&tft);   // Se dibuja en memoria y se manda completo: sin parpadeo

const int PIN_SENSOR = 34;
const int W = 320, H = 200;
const int CX = W / 2, CY = 175, RADIO = 150;
float suave = 0;            // Lectura filtrada

// Paleta del sprite: con 4 bits por pixel se usan hasta 16 colores exactos y poca memoria
enum { P_FONDO, P_VERDE, P_NARANJA, P_ROJO, P_TEXTO };
const uint16_t PALETA[] = {C_FONDO, C_VERDE, C_ACENTO, C_ROJO, C_TEXTO};

void dibujarMedidor(float porcentaje) {
  lienzo.fillScreen(P_FONDO);
  // Zonas: verde 0-60, naranja 60-85, rojo 85-100. 180 grados = izquierda, 270 = arriba
  lienzo.fillArc(CX, CY, RADIO, RADIO - 22, 180, 288, P_VERDE);
  lienzo.fillArc(CX, CY, RADIO, RADIO - 22, 288, 333, P_NARANJA);
  lienzo.fillArc(CX, CY, RADIO, RADIO - 22, 333, 360, P_ROJO);

  lienzo.setFont(&fonts::Font2);
  lienzo.setTextDatum(middle_center);
  lienzo.setTextColor(P_TEXTO);
  for (int i = 0; i <= 100; i += 20) {
    float a = radians(180 + i * 1.8);
    lienzo.drawNumber(i, CX + cos(a) * (RADIO - 38), CY + sin(a) * (RADIO - 38) - 4);
  }

  float a = radians(180 + porcentaje * 1.8);
  int px = CX + cos(a) * (RADIO - 30), py = CY + sin(a) * (RADIO - 30);
  int dx = -sin(a) * 6, dy = cos(a) * 6;
  lienzo.fillTriangle(CX + dx, CY + dy, CX - dx, CY - dy, px, py, P_TEXTO);
  lienzo.fillCircle(CX, CY, 12, P_NARANJA);
  lienzo.pushSprite(80, 42);
}

void setup() {
  iniciarTodo(tft);
  analogReadResolution(12);
  lienzo.setColorDepth(4);
  if (!lienzo.createSprite(W, H)) Serial.println("No alcanzo la memoria para el sprite");
  for (int i = 0; i < 5; i++) lienzo.setPaletteColor(i, PALETA[i]);
  encabezado(tft, "Medidor analogico - GPIO 34");
}

void loop() {
  if (revisarCalibracion(tft)) encabezado(tft, "Medidor analogico - GPIO 34");

  suave += (analogRead(PIN_SENSOR) - suave) * 0.2;   // Filtro para quitar ruido
  float porcentaje = suave * 100 / 4095;
  dibujarMedidor(porcentaje);

  char texto[40];
  snprintf(texto, sizeof(texto), "%.0f %%    %.2f V aprox.", porcentaje, suave * 3.3 / 4095);
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, texto, 80, 258, 320, 36, C_TEXTO, C_FONDO);
  delay(60);
}
