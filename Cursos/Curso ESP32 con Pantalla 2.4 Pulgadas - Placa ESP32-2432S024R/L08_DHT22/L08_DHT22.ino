/*
 ============================================================================
  LECCIÓN 8 - Sensor externo digital: DHT22 (temperatura y humedad)
 ============================================================================
  Objetivo:
    Conectar un sensor externo, usar su librería, manejar errores de
    lectura y presentar los datos en tarjetas.

  Conexión (conector CN1, cable JST de 4 pines):
      DHT22 VCC  -> 3.3V
      DHT22 DATA -> IO22
      DHT22 GND  -> GND
    Si usas el sensor "suelto" de 4 patas (no el módulo), pon una
    resistencia de 10 kohm entre VCC y DATA. Los módulos ya la traen.
    Con un DHT11 cambia TIPO_DHT a DHT11.

  Librería: "DHT sensor library" de Adafruit (instala también
            "Adafruit Unified Sensor" cuando te lo pida).

  Qué hace:
    Tres tarjetas: temperatura, humedad y sensación térmica, más los
    valores mínimo y máximo desde que se encendió. Si el sensor falla,
    lo indica en pantalla en lugar de mostrar números falsos.

  Conceptos:
    - El DHT22 solo entrega un dato nuevo cada 2 segundos: leer más rápido
      no sirve. Usamos millis() para no bloquear el programa.
    - NaN ("not a number"): lo que devuelve la librería si la lectura falla.
      Se detecta con isnan().
    - Sensación térmica (índice de calor): combina temperatura y humedad.

  Archivos: L08_DHT22.ino + placa.h
 ============================================================================
*/
#include "placa.h"
#include <DHT.h>

#define TIPO_DHT DHT22                     // o DHT11
DHT dht(PIN_SENSOR_DIGITAL, TIPO_DHT);     // IO22

float tMin = 999, tMax = -999;
int errores = 0;
bool zonaLimpia = false;   // false = hay un mensaje que borrar antes de las tarjetas

// Tarjeta con título arriba y valor grande. Devuelve nada; se redibuja completa.
void tarjeta(int x, int y, int w, int h, const char *titulo, const char *valor,
             const char *unidad, uint16_t acento) {
  tft.fillRoundRect(x, y, w, h, 10, C_SUP);
  tft.fillRoundRect(x + 10, y + 10, 4, 16, 2, acento);           // marca de color
  texto(titulo, x + 20, y + 23, C_TENUE, &FreeSans9pt7b);
  texto(valor, x + 12, y + h - 16, C_TEXTO, &FreeSansBold18pt7b);
  tft.setFont(&FreeSans9pt7b);                                  // la unidad sigue al valor
  tft.setTextColor(C_TENUE);
  tft.print(" ");
  tft.print(unidad);
}

void dibujarError() {
  zonaLimpia = false;
  tft.fillRect(0, 40, W, H - 40, C_FONDO);
  textoEnCaja("Sin lectura del sensor", 0, 90, W, 30, C_ROJO, &FreeSansBold12pt7b);
  textoEnCaja("Revisa VCC, DATA (IO22) y GND", 0, 125, W, 25, C_TENUE, &FreeSans9pt7b);
}

void dibujarDatos(float t, float h, float st) {
  char vt[12], vh[12], vs[12], linea[48];
  snprintf(vt, sizeof(vt), "%.1f", t);
  snprintf(vh, sizeof(vh), "%.0f", h);
  snprintf(vs, sizeof(vs), "%.1f", st);

  if (!zonaLimpia) {                        // borra el mensaje anterior una sola vez
    tft.fillRect(0, 40, W, H - 40, C_FONDO);
    zonaLimpia = true;
  }
  tarjeta(10, 44, 145, 92, "Temperatura", vt, "C", C_NARANJA);
  tarjeta(165, 44, 145, 92, "Humedad", vh, "%", C_ACENTO);

  // Tarjeta horizontal: título a la izquierda, valor a la derecha
  tft.fillRoundRect(10, 146, 300, 56, 10, C_SUP);
  tft.fillRoundRect(20, 166, 4, 16, 2, C_MORADO);
  texto("Sensacion termica", 30, 179, C_TENUE, &FreeSans9pt7b);
  char vsu[16];
  snprintf(vsu, sizeof(vsu), "%s C", vs);
  textoDer(vsu, 296, 185, C_TEXTO, &FreeSansBold18pt7b);

  snprintf(linea, sizeof(linea), "Min %.1f C   Max %.1f C   Errores %d", tMin, tMax, errores);
  tft.fillRect(0, 212, W, 28, C_FONDO);
  textoEnCaja(linea, 0, 212, W, 24, C_TENUE, &FreeSans9pt7b);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  dht.begin();
  tft.fillScreen(C_FONDO);
  texto("Clima", 12, 30, C_TEXTO, &FreeSansBold12pt7b);
  textoEnCaja("Leyendo sensor...", 0, 110, W, 30, C_TENUE, &FreeSans9pt7b);
}

void loop() {
  static unsigned long tLectura = 0;
  if (millis() - tLectura < 2000) return;   // el DHT22 da un dato cada 2 s
  tLectura = millis();

  float h = dht.readHumidity();
  float t = dht.readTemperature();          // en grados Celsius

  if (isnan(h) || isnan(t)) {               // lectura fallida
    errores++;
    Serial.println("Error de lectura del DHT");
    dibujarError();
    return;
  }

  float st = dht.computeHeatIndex(t, h, false);   // false = Celsius
  tMin = min(tMin, t);
  tMax = max(tMax, t);
  Serial.printf("T=%.1f C  H=%.0f %%  ST=%.1f C\n", t, h, st);
  dibujarDatos(t, h, st);
}

/*
  EJERCICIOS
  1. Cambia el color de la tarjeta de temperatura según el valor
     (azul < 18 C, verde 18-28 C, rojo > 28 C).
  2. Calcula el punto de rocío con la fórmula de Magnus y agrégalo.
  3. Desconecta el cable DATA con la placa encendida. ¿Qué muestra la
     pantalla? ¿Y al volver a conectarlo?
*/
