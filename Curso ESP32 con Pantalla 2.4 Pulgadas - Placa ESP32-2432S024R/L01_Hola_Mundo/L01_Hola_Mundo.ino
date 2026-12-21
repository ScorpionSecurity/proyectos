/*
 ============================================================================
  LECCIÓN 1 - Hola Mundo en la pantalla
 ============================================================================
  Objetivo:
    Encender la pantalla, pintar el fondo y escribir texto centrado.

  Qué hace:
    Muestra "Hola Mundo" grande y centrado, un subtítulo y un contador de
    segundos que se actualiza sin borrar toda la pantalla.

  Conceptos:
    - #include "placa.h": nuestra mini-librería con pines y funciones.
    - Coordenadas: (0,0) es la esquina superior izquierda; x crece a la
      derecha (hasta 319) y y hacia abajo (hasta 239).
    - Colores RGB565 (16 bits) y la función rgb(r, g, b) de placa.h.
    - Fuente integrada vs. FreeFonts.
    - Actualizar solo una zona: pintar un rectángulo encima y reescribir.

  Archivos de esta carpeta: L01_Hola_Mundo.ino + placa.h
 ============================================================================
*/
#include "placa.h"

unsigned long ultimoSegundo = 0;

void setup() {
  Serial.begin(115200);
  iniciarPantalla();             // ver placa.h, sección 2

  // 1) Fondo
  tft.fillScreen(C_FONDO);

  // 2) Título centrado: medimos el texto y lo ponemos en medio de la pantalla
  textoEnCaja("Hola, Marco", 0, 60, W, 50, C_TEXTO, &FreeSansBold24pt7b);

  // 3) Subtítulo con otro color y otra fuente
  textoEnCaja("¿Como Estas?", 0, 115, W, 30, C_ACENTO, &FreeSansBold12pt7b);

  // 4) Una línea decorativa
  tft.drawFastHLine(60, 155, W - 120, C_BORDE);

  // 5) Texto pequeño con la fuente integrada (5x7 píxeles, sin archivo)
  tft.setFont(NULL);                 // NULL = fuente integrada
  tft.setTextSize(1);
  tft.setTextColor(C_TENUE);
  tft.setCursor(8, H - 14);          // con la fuente integrada el cursor es la esquina superior
  tft.print("Curso ESP32 - Leccion 1");
}

void loop() {
  // Cada segundo, actualizamos SOLO la zona del contador
  if (millis() - ultimoSegundo >= 1000) {
    ultimoSegundo = millis();
    char buf[24];
    snprintf(buf, sizeof(buf), "Encendida: %lu s", millis() / 1000);

    tft.fillRect(0, 170, W, 30, C_FONDO);                          // borrar la zona
    textoEnCaja(buf, 0, 170, W, 30, C_TEXTO, &FreeSans9pt7b);    // escribir de nuevo
  }
}

/*
  EJERCICIOS
  1. Escribe tu nombre en lugar de "ESP32 Activa".
  2. Cambia C_FONDO por rgb(120, 0, 60). ¿Qué color obtienes?
  3. Quita la línea tft.fillRect(...) del loop. ¿Qué pasa con los números y por qué?
  4. Si el texto sale de lado, en espejo o con colores raros, ve a la lección 2.
*/
