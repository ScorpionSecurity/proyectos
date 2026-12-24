/*
  12 - Termometro e higrometro con DHT22 (o DHT11)
  Librerias: "DHT sensor library" y "Adafruit Unified Sensor" (ambas de Adafruit)

  DHT22:  VCC -> 3V3    DATA -> GPIO 21    GND -> GND
  Si tu sensor viene sin placa, agrega una resistencia de 10k entre DATA y 3V3.
*/
#include <DHT.h>
#include "Interfaz40.h"

#define TIPO_SENSOR DHT22      // Cambia a DHT11 si usas ese
const int PIN_DHT = 21;

Pantalla40 tft;
DHT dht(PIN_DHT, TIPO_SENSOR);

float tMin = 999, tMax = -999;
uint32_t ultimaLectura = 0;

void tarjeta(int x, const char *titulo, uint16_t color) {
  tft.fillRoundRect(x, 50, 222, 170, 10, C_PANEL);
  tft.fillRoundRect(x, 50, 222, 34, 10, color);
  tft.setFont(LETRA_MEDIA);
  tft.setTextDatum(middle_center);
  tft.setTextColor(C_TEXTO);
  tft.drawString(titulo, x + 111, 67);
}

void dibujarTodo() {
  encabezado(tft, "Temperatura y humedad");
  tarjeta(12, "Temperatura", C_ROJO);
  tarjeta(246, "Humedad", C_AZUL);
}

void leerSensor() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  char texto[50];
  if (isnan(t) || isnan(h)) {
    tft.setFont(LETRA_CHICA);
    textoEn(tft, "Sin respuesta del sensor: revisa el cableado", 0, 245, 480, 50, C_ROJO, C_FONDO);
    return;
  }
  tMin = min(tMin, t);
  tMax = max(tMax, t);

  tft.setFont(LETRA_GRANDE);
  snprintf(texto, sizeof(texto), "%.1f C", t);
  textoEn(tft, texto, 22, 100, 202, 100, C_TEXTO, C_PANEL);
  snprintf(texto, sizeof(texto), "%.0f %%", h);
  textoEn(tft, texto, 256, 100, 202, 100, C_TEXTO, C_PANEL);
  tft.setFont(LETRA_MEDIA);
  snprintf(texto, sizeof(texto), "Min %.1f C     Max %.1f C", tMin, tMax);
  textoEn(tft, texto, 0, 245, 480, 50, C_ACENTO, C_FONDO);
  Serial.printf("%.1f C, %.0f %%\n", t, h);
}

void setup() {
  iniciarTodo(tft);
  dht.begin();
  dibujarTodo();
}

void loop() {
  if (revisarCalibracion(tft)) dibujarTodo();
  if (millis() - ultimaLectura >= 2500) {   // El DHT22 necesita 2 s entre lecturas
    ultimaLectura = millis();
    leerSensor();
  }
  delay(10);
}
