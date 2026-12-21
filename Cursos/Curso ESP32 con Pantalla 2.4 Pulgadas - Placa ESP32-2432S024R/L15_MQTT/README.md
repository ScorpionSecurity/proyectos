# Lección 15 · MQTT: la placa como dispositivo IoT

**Nivel:** Avanzado

Publica los sensores en un broker MQTT y recibe órdenes a distancia.

## Vista previa

<p align="center">
<img src="vista_previa/L15_MQTT.png" alt="MQTT: la placa como dispositivo IoT" width="420">
</p>

## Qué vas a aprender

- Broker, temas, publicar y suscribirse
- Mensaje retenido y testamento (LWT)
- Órdenes de LED, brillo y mensaje
- Reconexión sin bloquear

## Qué necesitas

- **Hardware:** La placa y una red WiFi de 2.4 GHz. Opcional: DHT22 en CN1 (3.3V, IO22, GND).
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen, DHT sensor library, Adafruit Unified Sensor, PubSubClient

## Cómo usarla

1. Abre `L15_MQTT.ino` en el Arduino IDE.
2. En la pestaña `secretos.h` escribe tu WiFi y tu broker MQTT. No publiques ese archivo con tus datos reales.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L15_MQTT.ino`](L15_MQTT.ino) | Programa principal |
| [`L15_MQTT.pptx`](L15_MQTT.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |
| [`secretos.h`](secretos.h) | Tu WiFi y tu broker (plantilla con valores de ejemplo) |

## Ejercicios

1. Publica también un tema "BASE/boton" cuando se presione BOOT.
2. Agrega el comando "BASE/cmd/pitido" para sonar la bocina.
3. Con dos placas: haz que el LED de una refleje la luz que mide la otra.

[⬅️ Lección 14](../L14_Servidor_Web) · [Índice del curso](../README.md) · [Lección 16 ➡️](../L16_Node_RED)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
