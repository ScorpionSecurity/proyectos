/*
  secretos.h - Datos privados de tu red (lecciones 13 a 17)

  Escribe aquí el nombre y la contraseña de tu WiFi, y los datos de tu
  servidor MQTT. Este archivo está separado del código para que puedas
  compartir el programa (en clase, en GitHub o en un video) sin mostrar
  tus contraseñas: simplemente no compartas este archivo.

  IMPORTANTE: el ESP32 solo se conecta a redes de 2.4 GHz (no a 5 GHz).
*/
#pragma once

// --- WiFi ---
#define WIFI_SSID     "NombreDeTuRed"
#define WIFI_PASS     "TuContrasena"

// --- MQTT (lecciones 15 a 17) ---
// Para practicar puedes usar un servidor público de pruebas como
// test.mosquitto.org (cualquiera puede ver los mensajes: no envíes datos
// privados). En clase es mejor instalar Mosquitto en la misma computadora
// que Node-RED y poner aquí su dirección IP, por ejemplo "192.168.1.50".
#define MQTT_HOST     "test.mosquitto.org"
#define MQTT_PORT     1883
#define MQTT_USER     ""          // vacío si el servidor no pide usuario
#define MQTT_PASS     ""

// Prefijo de los temas MQTT. Cada equipo debe usar uno DIFERENTE
// (por ejemplo "curso/cyd/equipo3") para no mezclar sus datos.
#define MQTT_BASE     "curso/cyd/equipo1"
