/*
  18 - Estacion del clima
  Consulta Open-Meteo (no pide registro ni clave; gratis para uso no comercial).
  Libreria: ArduinoJson (version 7)
  Escribe tu red WiFi y las coordenadas de tu ciudad. No subas tu clave a GitHub.
*/
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "Red40.h"

const char *WIFI_RED   = "TU_RED_WIFI";
const char *WIFI_CLAVE = "TU_CLAVE";
const char *CIUDAD  = "San Juan del Rio";
const char *LATITUD = "20.39", *LONGITUD = "-99.99";
const uint32_t CADA_MS = 15 * 60 * 1000UL;   // Actualiza cada 15 minutos

Pantalla40 tft;
const Boton ACTUALIZAR = {320, 270, 150, 42, "Actualizar", C_VERDE};
uint32_t ultima = 0;

// Codigos del clima de la Organizacion Meteorologica Mundial
const char *descripcion(int c) {
  if (c == 0) return "Despejado";
  if (c <= 2) return "Parcialmente nublado";
  if (c == 3) return "Nublado";
  if (c <= 48) return "Niebla";
  if (c <= 57) return "Llovizna";
  if (c <= 67) return "Lluvia";
  if (c <= 77) return "Nieve";
  if (c <= 82) return "Chubascos";
  if (c <= 86) return "Nevadas";
  return "Tormenta";
}

void icono(int x, int y, int c) {
  if (c <= 2) {
    tft.fillCircle(x, y, 24, C_ACENTO);
    for (int i = 0; i < 8; i++) {
      float a = i * PI / 4;
      tft.drawLine(x + cos(a) * 30, y + sin(a) * 30, x + cos(a) * 40, y + sin(a) * 40, C_ACENTO);
    }
    if (c == 0) return;
  }
  tft.fillCircle(x - 10, y + 16, 16, C_SUAVE);
  tft.fillCircle(x + 12, y + 10, 21, C_SUAVE);
  tft.fillRoundRect(x - 26, y + 14, 62, 18, 9, C_SUAVE);
  if (c >= 51) for (int i = 0; i < 3; i++) tft.fillRect(x - 14 + i * 18, y + 37, 4, 13, C_AZUL);
}

void dato(int x, const char *nombre, const char *valor) {
  tft.fillRoundRect(x, 178, 148, 78, 8, C_PANEL);
  tft.setTextDatum(middle_center);
  tft.setFont(LETRA_CHICA);
  tft.setTextColor(C_SUAVE);
  tft.drawString(nombre, x + 74, 198);
  tft.setFont(LETRA_MEDIA);
  tft.setTextColor(C_TEXTO);
  tft.drawString(valor, x + 74, 232);
}

void actualizar() {
  ultima = millis();
  encabezado(tft, CIUDAD);
  ACTUALIZAR.dibujar(tft);
  tft.setFont(LETRA_MEDIA);
  if (WiFi.status() != WL_CONNECTED) {
    textoEn(tft, "Sin WiFi", 0, 120, 480, 40, C_ROJO, C_FONDO);
    return;
  }
  textoEn(tft, "Consultando...", 0, 120, 480, 40, C_SUAVE, C_FONDO);

  String url = String("https://api.open-meteo.com/v1/forecast?latitude=") + LATITUD +
               "&longitude=" + LONGITUD +
               "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m" +
               "&daily=temperature_2m_max,temperature_2m_min&timezone=auto&forecast_days=1";
  HTTPClient http;
  http.begin(url);           // Sin validar certificado: aceptable para datos publicos
  int codigo = http.GET();
  JsonDocument json;
  bool ok = codigo == 200 && !deserializeJson(json, http.getString());
  http.end();
  if (!ok) {
    char error[40];
    snprintf(error, sizeof(error), "Error al consultar (%d)", codigo);
    textoEn(tft, error, 0, 120, 480, 40, C_ROJO, C_FONDO);
    return;
  }

  char v[40];
  int c = json["current"]["weather_code"];
  tft.fillRect(0, 120, 480, 40, C_FONDO);
  icono(80, 90, c);
  snprintf(v, sizeof(v), "%.1f C", json["current"]["temperature_2m"].as<float>());
  tft.setFont(LETRA_GRANDE);
  textoEn(tft, v, 150, 50, 310, 60, C_TEXTO, C_FONDO);
  tft.setFont(LETRA_MEDIA);
  textoEn(tft, descripcion(c), 150, 118, 310, 40, C_ACENTO, C_FONDO);

  snprintf(v, sizeof(v), "%d %%", json["current"]["relative_humidity_2m"].as<int>());
  dato(10, "Humedad", v);
  snprintf(v, sizeof(v), "%.0f km/h", json["current"]["wind_speed_10m"].as<float>());
  dato(166, "Viento", v);
  snprintf(v, sizeof(v), "%.0f / %.0f C", json["daily"]["temperature_2m_min"][0].as<float>(),
           json["daily"]["temperature_2m_max"][0].as<float>());
  dato(322, "Min / Max", v);
  tft.setFont(LETRA_CHICA);
  tft.setTextDatum(middle_left);
  tft.setTextColor(C_SUAVE);
  tft.drawString("Datos: Open-Meteo.com", 14, 292);
}

void setup() {
  iniciarTodo(tft);
  conectarWiFi(tft, WIFI_RED, WIFI_CLAVE);
  actualizar();
}

void loop() {
  int32_t x, y;
  bool tocado = toqueNuevo(tft, x, y) && ACTUALIZAR.contiene(x, y);
  if (revisarCalibracion(tft) || tocado || millis() - ultima >= CADA_MS) actualizar();
  delay(10);
}
