/*
 ============================================================================
  registro.ino - Registro en microSD                        (lección 12)
 ============================================================================
  Un archivo CSV por día: /2026-11-19.csv
  Si todavía no llega la hora de internet, escribe en /sin_fecha.csv
  Columnas: hora,temp_c,hum_pct,luz_pct,io35_mv,alarma
 ============================================================================
*/

bool iniciarSD() {
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, sdSPI, 10000000)) return false;
  return SD.cardType() != CARD_NONE;
}

// Nombre del archivo del día y hora de la fila
void nombreYHora(char *archivo, int na, char *hora, int nh) {
  struct tm t;
  if (horaOk && getLocalTime(&t, 0)) {
    snprintf(archivo, na, "/%04d-%02d-%02d.csv", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);
    snprintf(hora, nh, "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  } else {
    snprintf(archivo, na, "/sin_fecha.csv");
    snprintf(hora, nh, "%lu", millis() / 1000);     // segundos desde el encendido
  }
}

void registrarSD() {
  char archivo[24], hora[16];
  nombreYHora(archivo, sizeof(archivo), hora, sizeof(hora));

  bool nuevo = !SD.exists(archivo);
  File f = SD.open(archivo, FILE_APPEND);
  if (!f) {                                       // ¿se sacó la tarjeta?
    sdOk = false;
    dibujarIndicadores();
    return;
  }
  if (nuevo) f.println("hora,temp_c,hum_pct,luz_pct,io35_mv,alarma");

  char t[12] = "", h[12] = "", l[12] = "";
  if (!isnan(valor[S_TEMP])) snprintf(t, sizeof(t), "%.1f", valor[S_TEMP]);
  if (!isnan(valor[S_HUM]))  snprintf(h, sizeof(h), "%.0f", valor[S_HUM]);
  if (!isnan(valor[S_LUZ]))  snprintf(l, sizeof(l), "%.0f", valor[S_LUZ]);
  f.printf("%s,%s,%s,%s,%d,%d\n", hora, t, h, l, (int)analogFiltrado, alarma ? 1 : 0);
  f.close();
  filasSD++;
}
