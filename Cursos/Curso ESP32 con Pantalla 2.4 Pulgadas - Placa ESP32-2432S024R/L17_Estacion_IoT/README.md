# Lección 17 · Proyecto final 2: Estación IoT

**Nivel:** Avanzado

El proyecto integral: interfaz táctil, sensores, microSD, WiFi, hora NTP, MQTT, Node-RED y alarma.

## Vista previa

<table>
<tr><td align="center"><img src="vista_previa/L17_Estacion_IoT.png" alt="Pantalla principal" width="250"><br>Pantalla principal</td><td align="center"><img src="vista_previa/L17_Estacion_IoT_aj.png" alt="Ajustes" width="250"><br>Ajustes</td><td align="center"><img src="vista_previa/L17_Estacion_IoT_alarma.png" alt="Alarma" width="250"><br>Alarma</td></tr>
<tr><td align="center"><img src="vista_previa/L17_Estacion_IoT_bri.png" alt="Brillo" width="250"><br>Brillo</td><td align="center"><img src="vista_previa/L17_Estacion_IoT_msg.png" alt="Mensaje recibido" width="250"><br>Mensaje recibido</td><td align="center"><img src="vista_previa/L17_Estacion_IoT_red.png" alt="Red" width="250"><br>Red</td></tr>
<tr><td align="center"><img src="vista_previa/L17_Estacion_IoT_sens.png" alt="Gráfica del sensor" width="250"><br>Gráfica del sensor</td></tr>
</table>

## Qué vas a aprender

- Dividir el programa en pestañas del IDE
- Un archivo CSV por día
- Telemetría y 4 órdenes por MQTT
- Alarma con LED, bocina y aviso en pantalla

## Qué necesitas

- **Hardware:** DHT22 en CN1 (3.3V, IO22, GND), potenciómetro de 10 kΩ en IO35 (P3) y microSD. Opcional: bocina.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen, DHT sensor library, Adafruit Unified Sensor, PubSubClient

## Cómo usarla

1. Abre `L17_Estacion_IoT.ino` en el Arduino IDE.
2. En la pestaña `secretos.h` escribe tu WiFi y tu broker MQTT. No publiques ese archivo con tus datos reales.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L17_Estacion_IoT.ino`](L17_Estacion_IoT.ino) | Programa principal |
| [`L17_Estacion_IoT.pptx`](L17_Estacion_IoT.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |
| [`red.ino`](red.ino) | WiFi, hora NTP y MQTT |
| [`registro.ino`](registro.ino) | Registro en microSD |
| [`secretos.h`](secretos.h) | Tu WiFi y tu broker (plantilla con valores de ejemplo) |

[⬅️ Lección 16](../L16_Node_RED) · [Índice del curso](../README.md)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
