/*
 ============================================================================
  LECCIÓN 2 - Orientación y colores: entender el controlador
 ============================================================================
  Objetivo:
    Que la pantalla se vea derecha y con los colores correctos en TU placa,
    entendiendo qué hace el registro MADCTL del controlador.

  Por qué hace falta:
    Distintos lotes de esta placa traen paneles montados de forma distinta
    (y a veces con controlador ST7789 en vez de ILI9341). Una configuración
    que funciona en una placa puede verse de lado o en espejo en otra.

  El registro MADCTL (orden 0x36) tiene bits que controlan el dibujo:
      bit 7  MY  : invierte el orden de las filas (espejo vertical)
      bit 6  MX  : invierte el orden de las columnas (espejo horizontal)
      bit 5  MV  : intercambia filas y columnas (gira 90°)
      bit 3  BGR : intercambia rojo y azul
    Las 8 combinaciones de MY, MX y MV dan las 8 orientaciones posibles.

  Qué hace:
    Un asistente que se maneja con el botón BOOT:
      - Pulsación corta: siguiente opción.
      - Pulsación larga (2 s): guardar.
    Paso 1: elige la orientación con el marco completo y las letras derechas.
    Paso 2: elige el modo de color donde ROJO, VERDE y AZUL son correctos.
    Lo elegido se guarda en la memoria flash y TODAS las lecciones siguientes
    lo usan automáticamente (placa.h lo lee en iniciarPantalla()).

  Conceptos:
    - Registros de un controlador y operaciones con bits (|, ^, &).
    - Preferences: guardar datos que sobreviven al apagado.
 ============================================================================
*/
#include "placa.h"

void mostrarResultado() {
  tft.fillScreen(C_FONDO);
  textoEnCaja("Configuracion guardada", 0, 40, W, 30, C_VERDE, &FreeSansBold12pt7b);

  char linea[40];
  snprintf(linea, sizeof(linea), "MADCTL = 0x%02X", oriBase);
  textoEnCaja(linea, 0, 85, W, 25, C_TEXTO, &FreeSans9pt7b);

  // Desglose de los bits, para explicarlo en clase
  snprintf(linea, sizeof(linea), "MY=%d  MX=%d  MV=%d",
           (oriBase >> 7) & 1, (oriBase >> 6) & 1, (oriBase >> 5) & 1);
  textoEnCaja(linea, 0, 110, W, 25, C_ACENTO, &FreeSans9pt7b);

  snprintf(linea, sizeof(linea), "BGR=%d  Invertir=%d", modoColor & 1, (modoColor >> 1) & 1);
  textoEnCaja(linea, 0, 135, W, 25, C_ACENTO, &FreeSans9pt7b);

  textoEnCaja("Presiona RESET para repetir", 0, 190, W, 25, C_TENUE, &FreeSans9pt7b);

  Serial.printf("Orientacion MADCTL=0x%02X, modoColor=%d\n", oriBase, modoColor);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  asistentePantalla();      // ver placa.h, sección 7
  mostrarResultado();
}

void loop() {
  // Nada: el asistente corre una vez en setup().
}

/*
  EJERCICIOS
  1. Anota el valor MADCTL de tu placa y compáralo con el de un compañero.
  2. Calcula a mano qué valor tendría MADCTL con MY=1, MX=0, MV=1.
  3. En placa.h, aplicarPantalla() usa "oriBase ^ 0xC0" para girar 180°.
     Explica por qué invertir MX y MY a la vez equivale a girar 180°.
*/
