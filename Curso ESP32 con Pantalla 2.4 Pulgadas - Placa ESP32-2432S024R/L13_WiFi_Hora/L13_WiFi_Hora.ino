/*
 ============================================================================
  LECCIÓN 13 - WiFi y hora exacta desde internet (NTP)
 ============================================================================
  Objetivo:
    Conectar la placa a una red WiFi sin bloquear el programa, mostrar la
    calidad de la señal y obtener la fecha y hora reales de internet.

  Antes de cargar:
    Abre la pestaña secretos.h y escribe el nombre y la contraseña de tu
    red WiFi de 2.4 GHz.

  Qué hace:
    - Pantalla de estado: red, dirección IP, intensidad de señal (RSSI)
      con barras y un reloj grande con la fecha.
    - Si la red se cae, vuelve a conectarse sola.
    - LED: azul = conectando, verde = conectado, rojo = sin red.

  Conceptos:
    - Modo estación (STA): la placa se une a una red como un celular.
    - Conexión NO bloqueante: WiFi.begin() y luego revisar WiFi.status()
      en el loop, en lugar de esperar con un while.
    - RSSI en dBm: -50 es excelente, -70 aceptable, -85 muy débil.
    - NTP: un servidor de internet nos da la hora; configTzTime() la
      ajusta a nuestra zona horaria.
    - Zona horaria de la Ciudad de México: "CST6" (UTC-6, sin horario de
      verano desde 2022). Cambia ZONA_HORARIA si estás en otra región.

  Archivos: L13_WiFi_Hora.ino + placa.h + secretos.h
 ============================================================================
*/
#include "placa.h"
#include "secretos.h"
#include <WiFi.h>
#include <time.h>

#define ZONA_HORARIA "CST6"      // Ciudad de México

const char *DIAS[]  = { "Dom", "Lun", "Mar", "Mie", "Jue", "Vie", "Sab" };
const char *MESES[] = { "ene", "feb", "mar", "abr", "may", "jun", "jul", "ago", "sep", "oct", "nov", "dic" };

unsigned long ultimoIntento = 0;
bool horaConfigurada = false;

// ---------------------------------------------------------------------------
// WiFi
// ---------------------------------------------------------------------------
void conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);   // empieza a conectarse y regresa de inmediato
  ultimoIntento = millis();
}

// Se llama en cada loop: revisa la conexión y reintenta si hace falta
void mantenerWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    if (!horaConfigurada) {
      configTzTime(ZONA_HORARIA, "pool.ntp.org", "time.nist.gov");
      horaConfigurada = true;
    }
    return;
  }
  if (millis() - ultimoIntento > 15000) {   // reintentar cada 15 s
    WiFi.disconnect();
    conectarWiFi();
  }
}

// ---------------------------------------------------------------------------
// Interfaz
// ---------------------------------------------------------------------------
// Barras de señal: 4 barras según el RSSI
void barrasSenal(int x, int y, int rssi, bool conectado) {
  int nivel = !conectado ? 0 : rssi > -55 ? 4 : rssi > -65 ? 3 : rssi > -75 ? 2 : 1;
  for (int i = 0; i < 4; i++) {
    int h = 6 + i * 5;
    tft.fillRoundRect(x + i * 9, y - h, 6, h, 2, i < nivel ? C_VERDE : C_SUP2);
  }
}

void dibujarEstado() {
  bool conectado = WiFi.status() == WL_CONNECTED;
  char linea[48];

  tft.fillRoundRect(10, 40, W - 20, 70, 10, C_SUP);
  texto(WIFI_SSID, 22, 64, C_TEXTO, &FreeSansBold9pt7b);
  barrasSenal(W - 60, 70, WiFi.RSSI(), conectado);

  if (conectado) {
    snprintf(linea, sizeof(linea), "IP %s   %d dBm", WiFi.localIP().toString().c_str(), (int)WiFi.RSSI());
    texto(linea, 22, 94, C_TENUE, &FreeSans9pt7b);
    ledRGB(false, true, false);
  } else {
    texto("Conectando...", 22, 94, C_NARANJA, &FreeSans9pt7b);
    ledRGB(false, false, true);
  }
}

void dibujarReloj() {
  struct tm t;
  tft.fillRoundRect(10, 120, W - 20, 110, 10, C_SUP);
  if (!getLocalTime(&t, 10)) {               // aún no llega la hora de internet
    textoEnCaja("Esperando hora...", 10, 120, W - 20, 110, C_TENUE, &FreeSans9pt7b);
    return;
  }
  char hora[12], fecha[32];
  snprintf(hora, sizeof(hora), "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  snprintf(fecha, sizeof(fecha), "%s %d de %s de %d", DIAS[t.tm_wday], t.tm_mday,
           MESES[t.tm_mon], t.tm_year + 1900);
  textoEnCaja(hora, 10, 128, W - 20, 60, C_TEXTO, &FreeSansBold24pt7b);
  textoEnCaja(fecha, 10, 190, W - 20, 30, C_ACENTO, &FreeSans9pt7b);
}

void setup() {
  Serial.begin(115200);
  iniciarPantalla();
  iniciarLedRGB();
  tft.fillScreen(C_FONDO);
  texto("WiFi y hora", 12, 28, C_TEXTO, &FreeSansBold12pt7b);
  conectarWiFi();
}

void loop() {
  static unsigned long tPantalla = 0;
  mantenerWiFi();
  if (millis() - tPantalla >= 1000) {
    tPantalla = millis();
    dibujarEstado();
    dibujarReloj();
  }
}

/*
  EJERCICIOS
  1. Aléjate del router con la placa y observa cómo cambian el RSSI y las barras.
  2. Muestra la hora en formato de 12 horas con "a.m." y "p.m.".
  3. Escanea las redes cercanas con WiFi.scanNetworks() y muéstralas en una lista.
*/
