/*
 ============================================================================
  LECCIÓN 15 - MQTT: la placa como dispositivo IoT
 ============================================================================
  Objetivo:
    Publicar las lecturas de los sensores en un servidor MQTT (broker) y
    recibir órdenes desde cualquier lugar: otra placa, una app o Node-RED.

  ¿Qué es MQTT?
    Un protocolo ligero de "publicar y suscribirse". Nadie habla directo
    con nadie: todos se conectan a un BROKER. Quien tiene datos los
    PUBLICA en un TEMA ("curso/cyd/equipo1/telemetria") y quien los quiere
    se SUSCRIBE a ese tema. Es el idioma más común del Internet de las Cosas.

  Antes de cargar: en secretos.h escribe tu WiFi, el broker y un
  MQTT_BASE propio (cada equipo uno distinto).

  Librería: "PubSubClient" de Nick O'Leary.

  Temas que usa (BASE = MQTT_BASE de secretos.h):
    Publica:
      BASE/estado        "en linea" / "desconectado"  (retenido, con testamento)
      BASE/telemetria    {"luz":62,"io35":1180,"temp":24.6,"hum":48,"rssi":-61}
    Escucha:
      BASE/cmd/led       rojo | verde | azul | amarillo | apagado
      BASE/cmd/brillo    0 a 100
      BASE/cmd/mensaje   texto que aparece en la pantalla

  Conceptos:
    - Broker, tema, publicar, suscribirse, QoS 0.
    - Mensaje retenido: el broker guarda el último y lo entrega a quien
      se suscriba después.
    - Testamento (Last Will): si la placa se desconecta de golpe, el broker
      publica "desconectado" por ella.
    - Reconexión sin bloquear el programa.

  Probar sin Node-RED: instala MQTT Explorer en tu computadora, conéctate
  al mismo broker y suscríbete a  curso/cyd/#

  Archivos: L15_MQTT.ino + placa.h + secretos.h
 ============================================================================
*/
#include "placa.h"
#include "secretos.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

WiFiClient red;
PubSubClient mqtt(red);
DHT dht(PIN_SENSOR_DIGITAL, DHT22);

const unsigned long INTERVALO_MS = 5000;   // publicar cada 5 s

char idCliente[32];                        // nombre único de la placa ante el broker
unsigned long enviados = 0, recibidos = 0;
char ultimoRecibido[48] = "--";
char mensajePantalla[40] = "";
bool hayCambios = true;                    // ¿hay que redibujar la pantalla?

// Arma un tema completo: tema("telemetria") -> "curso/cyd/equipo1/telemetria"
String tema(const char *sufijo) {
  return String(MQTT_BASE) + "/" + sufijo;
}

// ---------------------------------------------------------------------------
// Mensajes que llegan del broker
// ---------------------------------------------------------------------------
void alRecibir(char *topico, byte *datos, unsigned int largo) {
  char texto[41];
  int n = min((int)largo, 40);
  memcpy(texto, datos, n);
  texto[n] = '\0';                          // los datos no traen fin de cadena
  String t = topico;
  recibidos++;

  if (t == tema("cmd/led")) {
    String c = texto;
    ledRGB(c == "rojo" || c == "amarillo", c == "verde" || c == "amarillo", c == "azul");
  } else if (t == tema("cmd/brillo")) {
    fijarBrillo(constrain(atoi(texto), 5, 100) * 255 / 100);
  } else if (t == tema("cmd/mensaje")) {
    snprintf(mensajePantalla, sizeof(mensajePantalla), "%s", texto);
  }
  snprintf(ultimoRecibido, sizeof(ultimoRecibido), "%s = %s", t.substring(t.lastIndexOf('/') + 1).c_str(), texto);
  Serial.printf("<- %s : %s\n", topico, texto);
  hayCambios = true;
}

// ---------------------------------------------------------------------------
// Conexión (WiFi + MQTT) sin bloquear
// ---------------------------------------------------------------------------
void mantenerConexion() {
  static unsigned long tIntento = 0;
  if (WiFi.status() != WL_CONNECTED) return;      // WiFi.begin() ya está trabajando
  if (mqtt.connected()) return;
  if (millis() - tIntento < 5000) return;          // reintentar cada 5 s
  tIntento = millis();

  String estado = tema("estado");
  // connect(id, usuario, clave, temaTestamento, qos, retenido, mensajeTestamento)
  bool ok = mqtt.connect(idCliente,
                         strlen(MQTT_USER) ? MQTT_USER : nullptr,
                         strlen(MQTT_PASS) ? MQTT_PASS : nullptr,
                         estado.c_str(), 0, true, "desconectado");
  if (ok) {
    mqtt.publish(estado.c_str(), "en linea", true);       // retenido
    mqtt.subscribe(tema("cmd/#").c_str());                 // # = todos los subtemas
  }
  hayCambios = true;
}

void publicarTelemetria() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  char tt[12] = "null", hh[12] = "null";          // null en JSON = "sin dato"
  if (!isnan(t)) snprintf(tt, sizeof(tt), "%.1f", t);
  if (!isnan(h)) snprintf(hh, sizeof(hh), "%.0f", h);

  int luzPct = 100 - analogRead(PIN_LDR) * 100 / 4095;   // aproximado (ver L07)
  char json[128];
  snprintf(json, sizeof(json), "{\"luz\":%d,\"io35\":%d,\"temp\":%s,\"hum\":%s,\"rssi\":%d}",
           luzPct, analogReadMilliVolts(PIN_SENSOR_ANALOG), tt, hh, (int)WiFi.RSSI());
  if (mqtt.publish(tema("telemetria").c_str(), json)) enviados++;
  Serial.printf("-> %s\n", json);
  hayCambios = true;
}

// ---------------------------------------------------------------------------
// Pantalla
// ---------------------------------------------------------------------------
void punto(int x, int y, bool ok) {
  tft.fillCircle(x, y, 6, ok ? C_VERDE : C_ROJO);
}

void dibujarPantalla() {
  char linea[64];
  bool wifi = WiFi.status() == WL_CONNECTED;

  tft.fillRoundRect(10, 38, W - 20, 62, 10, C_SUP);
  punto(26, 56, wifi);
  texto(wifi ? WiFi.localIP().toString().c_str() : "Conectando WiFi...", 40, 62, C_TEXTO, &FreeSans9pt7b);
  punto(26, 84, mqtt.connected());
  snprintf(linea, sizeof(linea), "%s:%d", MQTT_HOST, MQTT_PORT);
  texto(linea, 40, 90, mqtt.connected() ? C_TEXTO : C_TENUE, &FreeSans9pt7b);

  tft.fillRoundRect(10, 108, W - 20, 74, 10, C_SUP);
  texto(MQTT_BASE, 22, 130, C_ACENTO, &FreeSansBold9pt7b);
  snprintf(linea, sizeof(linea), "Enviados %lu   Recibidos %lu", enviados, recibidos);
  texto(linea, 22, 152, C_TEXTO, &FreeSans9pt7b);
  snprintf(linea, sizeof(linea), "Ultimo: %s", ultimoRecibido);
  texto(linea, 22, 172, C_TENUE, &FreeSans9pt7b);

  tft.fillRoundRect(10, 190, W - 20, 42, 10, C_SUP);
  textoEnCaja(mensajePantalla[0] ? mensajePantalla : "Mensajes de cmd/mensaje", 10, 190, W - 20, 42,
              mensajePantalla[0] ? C_TEXTO : C_TENUE, &FreeSansBold9pt7b);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarLedRGB();
  dht.begin();

  // ID único a partir de la dirección MAC (dos placas no pueden usar el mismo)
  snprintf(idCliente, sizeof(idCliente), "cyd-%llx", (unsigned long long)ESP.getEfuseMac());

  tft.fillScreen(C_FONDO);
  texto("MQTT", 12, 28, C_TEXTO, &FreeSansBold12pt7b);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(alRecibir);
  mqtt.setBufferSize(512);
}

void loop() {
  static unsigned long tPublicar = 0, tPantalla = 0;

  mantenerConexion();
  mqtt.loop();                               // procesa mensajes entrantes

  if (mqtt.connected() && millis() - tPublicar >= INTERVALO_MS) {
    tPublicar = millis();
    publicarTelemetria();
  }

  // Redibujar solo si algo cambió (o cada 2 s para el estado de conexión)
  if (hayCambios || millis() - tPantalla >= 2000) {
    hayCambios = false;
    tPantalla = millis();
    dibujarPantalla();
  }
}

/*
  EJERCICIOS
  1. Publica también un tema "BASE/boton" cuando se presione BOOT.
  2. Agrega el comando "BASE/cmd/pitido" para sonar la bocina.
  3. Con dos placas: haz que el LED de una refleje la luz que mide la otra.
*/
