/*
 ============================================================================
  LECCIÓN 14 - Servidor web: ver y controlar la placa desde el navegador
 ============================================================================
  Objetivo:
    Convertir la placa en un pequeño servidor web: cualquier celular o
    computadora de la misma red puede ver los sensores en vivo y mandar
    órdenes (color del LED, brillo, mensaje en pantalla).

  Antes de cargar: escribe tu red en secretos.h.

  Cómo usarlo:
    1. Carga el programa y espera a que la pantalla muestre la dirección IP.
    2. En el navegador de un celular conectado a la MISMA red, abre
       http://cyd.local  (o la IP que aparece, por ejemplo http://192.168.1.80)

  Qué hace:
    - "/"        Página web con los valores en vivo y botones de control.
    - "/datos"   Devuelve los sensores en formato JSON (la página lo pide
                 cada segundo con JavaScript).
    - "/led?c=rojo|verde|azul|apagado"   Cambia el LED RGB.
    - "/brillo?v=0..100"                 Cambia el brillo de la pantalla.
    - "/mensaje?t=Hola"                  Muestra un texto en la pantalla.
    La pantalla de la placa muestra la IP, cuántas peticiones llegaron y
    la última orden recibida.

  Conceptos:
    - Cliente / servidor, peticiones HTTP GET, rutas y parámetros.
    - JSON: el formato que usan casi todas las aplicaciones web e IoT.
    - mDNS: encontrar la placa por nombre (cyd.local) en lugar de por IP.
    - La página HTML vive dentro del programa como un texto (R"rawliteral").

  Archivos: L14_Servidor_Web.ino + placa.h + secretos.h
 ============================================================================
*/
#include "placa.h"
#include "secretos.h"
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

WebServer servidor(80);          // puerto 80 = HTTP
unsigned long peticiones = 0;
char ultimaOrden[40] = "ninguna";
char mensaje[40] = "";

// ---------------------------------------------------------------------------
// Página web (HTML + CSS + JavaScript) guardada como texto
// ---------------------------------------------------------------------------
const char PAGINA[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="es"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 CYD</title>
<style>
 body{font-family:system-ui,sans-serif;background:#0e1118;color:#ecf0f5;margin:0;padding:16px}
 h1{font-size:20px;margin:0 0 12px}
 .tarjetas{display:grid;grid-template-columns:1fr 1fr;gap:10px}
 .t{background:#20263a;border-radius:10px;padding:12px}
 .t small{color:#8792a5} .t b{display:block;font-size:28px;margin-top:4px}
 button{border:0;border-radius:8px;padding:12px;font-size:16px;color:#fff;margin:4px 4px 0 0}
 input{width:100%}
</style></head><body>
<h1>Panel web de la ESP32</h1>
<div class="tarjetas">
 <div class="t"><small>Luz (ADC)</small><b id="luz">--</b></div>
 <div class="t"><small>IO35 (mV)</small><b id="io35">--</b></div>
 <div class="t"><small>Encendida (s)</small><b id="seg">--</b></div>
 <div class="t"><small>Senal WiFi (dBm)</small><b id="rssi">--</b></div>
</div>
<h1 style="margin-top:18px">LED RGB</h1>
<button style="background:#e84848" onclick="go('/led?c=rojo')">Rojo</button>
<button style="background:#26c26e" onclick="go('/led?c=verde')">Verde</button>
<button style="background:#00a8ff" onclick="go('/led?c=azul')">Azul</button>
<button style="background:#2e3648" onclick="go('/led?c=apagado')">Apagar</button>
<h1 style="margin-top:18px">Brillo de la pantalla</h1>
<input type="range" min="5" max="100" value="100" onchange="go('/brillo?v='+this.value)">
<h1 style="margin-top:18px">Mensaje a la pantalla</h1>
<input id="m" maxlength="30" placeholder="Escribe un mensaje" style="padding:10px;font-size:16px;box-sizing:border-box">
<button style="background:#965cdc" onclick="go('/mensaje?t='+encodeURIComponent(m.value))">Enviar</button>
<script>
function go(u){ fetch(u); }
async function actualizar(){
  try{
    const d = await (await fetch('/datos')).json();
    luz.textContent=d.luz; io35.textContent=d.io35; seg.textContent=d.seg; rssi.textContent=d.rssi;
  }catch(e){}
}
setInterval(actualizar,1000); actualizar();
</script></body></html>
)rawliteral";

// ---------------------------------------------------------------------------
// Rutas del servidor
// ---------------------------------------------------------------------------
void registrarOrden(const char *texto) {
  peticiones++;
  snprintf(ultimaOrden, sizeof(ultimaOrden), "%s", texto);
}

void rutaInicio() {
  peticiones++;
  servidor.send_P(200, "text/html", PAGINA);
}

void rutaDatos() {
  peticiones++;
  char json[96];
  snprintf(json, sizeof(json), "{\"luz\":%d,\"io35\":%d,\"seg\":%lu,\"rssi\":%d}",
           analogRead(PIN_LDR), analogReadMilliVolts(PIN_SENSOR_ANALOG), millis() / 1000, (int)WiFi.RSSI());
  servidor.send(200, "application/json", json);
}

void rutaLed() {
  String c = servidor.arg("c");                 // parámetro ?c=...
  ledRGB(c == "rojo", c == "verde", c == "azul");
  registrarOrden(("LED " + c).c_str());
  servidor.send(200, "text/plain", "ok");
}

void rutaBrillo() {
  int v = constrain(servidor.arg("v").toInt(), 5, 100);
  fijarBrillo(v * 255 / 100);
  char t[24];
  snprintf(t, sizeof(t), "Brillo %d%%", v);
  registrarOrden(t);
  servidor.send(200, "text/plain", "ok");
}

void rutaMensaje() {
  snprintf(mensaje, sizeof(mensaje), "%s", servidor.arg("t").c_str());
  registrarOrden("Mensaje nuevo");
  servidor.send(200, "text/plain", "ok");
}

// ---------------------------------------------------------------------------
// Pantalla
// ---------------------------------------------------------------------------
void dibujarPantalla() {
  char linea[48];
  bool conectado = WiFi.status() == WL_CONNECTED;

  tft.fillRoundRect(10, 40, W - 20, 64, 10, C_SUP);
  if (conectado) {
    texto("Abre en el navegador:", 22, 62, C_TENUE, &FreeSans9pt7b);
    snprintf(linea, sizeof(linea), "http://%s", WiFi.localIP().toString().c_str());
    texto(linea, 22, 90, C_ACENTO, &FreeSansBold12pt7b);
  } else {
    texto("Conectando a WiFi...", 22, 80, C_NARANJA, &FreeSansBold9pt7b);
  }

  tft.fillRoundRect(10, 112, W - 20, 64, 10, C_SUP);
  snprintf(linea, sizeof(linea), "Peticiones: %lu", peticiones);
  texto(linea, 22, 136, C_TEXTO, &FreeSans9pt7b);
  snprintf(linea, sizeof(linea), "Ultima orden: %s", ultimaOrden);
  texto(linea, 22, 162, C_TENUE, &FreeSans9pt7b);

  tft.fillRoundRect(10, 184, W - 20, 46, 10, C_SUP);
  textoEnCaja(mensaje[0] ? mensaje : "(sin mensaje)", 10, 184, W - 20, 46,
              mensaje[0] ? C_TEXTO : C_TENUE, &FreeSansBold12pt7b);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarLedRGB();
  tft.fillScreen(C_FONDO);
  texto("Servidor web", 12, 28, C_TEXTO, &FreeSansBold12pt7b);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED && millis() < 20000) {   // máximo 20 s
    dibujarPantalla();
    delay(500);
  }
  MDNS.begin("cyd");                         // http://cyd.local

  servidor.on("/", rutaInicio);
  servidor.on("/datos", rutaDatos);
  servidor.on("/led", rutaLed);
  servidor.on("/brillo", rutaBrillo);
  servidor.on("/mensaje", rutaMensaje);
  servidor.begin();
  dibujarPantalla();
}

void loop() {
  static unsigned long tPantalla = 0;
  servidor.handleClient();                   // atender a los navegadores
  if (millis() - tPantalla >= 1000) {
    tPantalla = millis();
    dibujarPantalla();
  }
}

/*
  EJERCICIOS
  1. Agrega a la página una tarjeta con la temperatura del DHT22.
  2. Agrega la ruta "/pitido" que haga sonar la bocina.
  3. Cambia los colores de la página web para que combinen con los de la pantalla.
*/
