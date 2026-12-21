/*
 ============================================================================
  LECCIÓN 0 - Blink RGB: el "Hola Mundo" del hardware
 ============================================================================
  Objetivo:
    Comprobar que la placa, el cable y el Arduino IDE funcionan, y aprender
    la estructura básica de un programa: setup(), loop(), pines y Serial.

  Qué hace:
    Enciende el LED RGB de la placa en una secuencia de colores y escribe
    en el Monitor Serie qué color está mostrando.

  Conceptos:
    - setup() se ejecuta UNA vez al encender; loop() se repite para siempre.
    - pinMode / digitalWrite: configurar y controlar una salida digital.
    - LED de ÁNODO COMÚN: se enciende con LOW (al revés de lo que se espera).
    - millis(): medir el tiempo SIN detener el programa (a diferencia de delay).

  Hardware: solo la placa (el LED RGB está junto a la pantalla).
  Monitor Serie: 115200 baudios.
 ============================================================================
*/

// Pines del LED RGB (en la placa están unidos a estos GPIO).
// Comprobado en la placa del curso: verde = 17 y azul = 16.
// Si al correr el programa ves "rojo, azul, verde" en vez de "rojo, verde,
// azul", tu placa los tiene al revés: intercambia LED_G y LED_B.
const int LED_R = 4;
const int LED_G = 17;
const int LED_B = 16;

// Tabla de colores: cada fila dice qué patas encender {rojo, verde, azul}
const bool COLORES[8][3] = {
  { 1, 0, 0 },   // rojo
  { 0, 1, 0 },   // verde
  { 0, 0, 1 },   // azul
  { 1, 1, 0 },   // amarillo  (rojo + verde)
  { 0, 1, 1 },   // cian      (verde + azul)
  { 1, 0, 1 },   // magenta   (rojo + azul)
  { 1, 1, 1 },   // blanco    (los tres)
  { 0, 0, 0 },   // apagado
};
const char *NOMBRES[8] = { "rojo", "verde", "azul", "amarillo", "cian", "magenta", "blanco", "Apagado" };

const unsigned long INTERVALO_MS = 2000;   // tiempo que dura cada color

int colorActual = 0;                      // índice en la tabla
unsigned long ultimoCambio = 0;           // momento del último cambio (ms)

// Enciende el LED con la combinación indicada.
// Recuerda: LOW = encendido, HIGH = apagado (ánodo común).
void mostrarColor(int i) {
  digitalWrite(LED_R, COLORES[i][0] ? LOW : HIGH);
  digitalWrite(LED_G, COLORES[i][1] ? LOW : HIGH);
  digitalWrite(LED_B, COLORES[i][2] ? LOW : HIGH);
  Serial.printf("Color %d: %s\n", i, NOMBRES[i]);
}

void setup() {
  Serial.begin(115200);              // abre la comunicación con la PC
  delay(300);                        // da tiempo a que se abra el monitor
  Serial.println("\nLeccion 0: Blink RGB");

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  mostrarColor(colorActual);
  ultimoCambio = millis();
}

void loop() {
  // Patrón "sin bloqueo": preguntamos si ya pasó el intervalo.
  // Mientras no pase, loop() sigue corriendo y podría hacer otras cosas.
  if (millis() - ultimoCambio >= INTERVALO_MS) {
    ultimoCambio = millis();
    colorActual = (colorActual + 1) % 8;   // 0,1,2,...,6,0,1,...
    mostrarColor(colorActual);
  }
}

/*
  EJERCICIOS
  1. Cambia INTERVALO_MS a 200 y a 2000. ¿Qué cambia?
  2. Agrega un octavo estado "apagado" {0,0,0} a la tabla.
  3. Verifica tu placa: la secuencia correcta es rojo, verde, azul, amarillo,
     cian, magenta y blanco. Si el amarillo se ve magenta, intercambia los
     pines del verde y el azul.
  4. Reescribe loop() usando delay(INTERVALO_MS). Explica por qué esa versión
     no podría, al mismo tiempo, leer un botón con rapidez.
*/
