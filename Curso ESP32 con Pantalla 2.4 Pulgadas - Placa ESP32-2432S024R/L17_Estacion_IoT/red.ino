/*
 ============================================================================
  red.ino - WiFi, hora por internet (NTP) y MQTT        (lecciones 13 y 15)
 ============================================================================
  Las variables globales (mqtt, idCliente, horaOk, ...) están declaradas en
  la pestaña principal. Aquí solo hay funciones.
 ============================================================================
*/

#define ZONA_HORARIA "CST6"   // Ciudad de México (UTC-6, sin horario de verano)

// Arma un tema completo: tema("telemetria") -> "curso/cyd/equipo1/telemetria"
String tema(const char *sufijo) {
  return String(MQTT_BASE) + "/" + sufijo;
}

void iniciarRed() {
  snprintf(idCliente, sizeof(idCliente), "cyd-%llx", (unsigned long long)ESP.getEfuseMac());
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(alRecibirMqtt);
  mqtt.setBufferSize(512);
}

// Hora "HH:MM" si ya llegó por NTP; si no, tiempo encendida "mm:ss"
void horaTexto(char *buf, int n) {
  struct tm t;
  if (horaOk && getLocalTime(&t, 0)) {
    snprintf(buf, n, "%02d:%02d", t.tm_hour, t.tm_min);
  } else {
    unsigned long s = millis() / 1000;
    snprintf(buf, n, "%02lu:%02lu", (s / 60) % 100, s % 60);
  }
}

// Llamar en cada loop: nunca se queda esperando
void mantenerRed() {
  static unsigned long tWifi = 0, tMqtt = 0;
  static bool ntpPedido = false;

  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - tWifi > 20000) {             // reintento manual cada 20 s
      tWifi = millis();
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASS);
    }
    return;
  }

  // Hora: se pide una vez; getLocalTime() confirma cuando ya llegó
  if (!ntpPedido) {
    configTzTime(ZONA_HORARIA, "pool.ntp.org", "time.nist.gov");
    ntpPedido = true;
  }
  if (!horaOk) {
    struct tm t;
    horaOk = getLocalTime(&t, 0) && t.tm_year > 120;   // año > 2020 = hora válida
  }

  // MQTT
  if (mqtt.connected()) {
    mqtt.loop();
  } else if (millis() - tMqtt > 5000) {
    tMqtt = millis();
    String estado = tema("estado");
    if (mqtt.connect(idCliente,
                     strlen(MQTT_USER) ? MQTT_USER : nullptr,
                     strlen(MQTT_PASS) ? MQTT_PASS : nullptr,
                     estado.c_str(), 0, true, "desconectado")) {
      mqtt.publish(estado.c_str(), "en linea", true);
      mqtt.subscribe(tema("cmd/#").c_str());
    }
  }
}

// Publica el JSON que entiende el tablero de Node-RED (lección 16)
void publicarTelemetria() {
  char t[12] = "null", h[12] = "null", l[12] = "null";
  if (!isnan(valor[S_TEMP])) snprintf(t, sizeof(t), "%.1f", valor[S_TEMP]);
  if (!isnan(valor[S_HUM]))  snprintf(h, sizeof(h), "%.0f", valor[S_HUM]);
  if (!isnan(valor[S_LUZ]))  snprintf(l, sizeof(l), "%.0f", valor[S_LUZ]);
  char json[200];
  snprintf(json, sizeof(json),
           "{\"temp\":%s,\"hum\":%s,\"luz\":%s,\"io35\":%d,\"rssi\":%d,\"alarma\":%s,\"umbral\":%.0f,\"sd\":%s}",
           t, h, l, (int)analogFiltrado, (int)WiFi.RSSI(), alarma ? "true" : "false",
           umbralAlarma, (sdOk && registrando) ? "true" : "false");
  if (mqtt.publish(tema("telemetria").c_str(), json)) enviadosMqtt++;
}

// Órdenes que llegan del broker
void alRecibirMqtt(char *topico, byte *datos, unsigned int largo) {
  char texto[41];
  int n = min((int)largo, 40);
  memcpy(texto, datos, n);
  texto[n] = '\0';
  String t = topico, c = texto;

  if (t == tema("cmd/led")) {
    if (c == "auto") {
      ledManual = false;
    } else {
      ledManual = true;
      tLedManual = millis();
      ledRGB(c == "rojo" || c == "amarillo", c == "verde" || c == "amarillo", c == "azul");
    }
  } else if (t == tema("cmd/brillo")) {
    if (c == "auto") {
      brilloAuto = true;
    } else {
      brilloAuto = false;
      cambiarBrillo(constrain(c.toInt(), 5, 100) * 255 / 100);
    }
    if (pantalla == P_BRILLO) irA(P_BRILLO);
  } else if (t == tema("cmd/umbral")) {
    cambiarUmbral(c.toFloat());
  } else if (t == tema("cmd/mensaje")) {
    snprintf(mensajeRemoto, sizeof(mensajeRemoto), "%s", texto);
    tMensaje = millis();
    dibujarMensajeRemoto();
    bip(1500, 40);
  }
}
