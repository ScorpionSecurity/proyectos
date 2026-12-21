# Lección 14 · Servidor web desde el navegador

**Nivel:** Avanzado

Ve los sensores en vivo y controla el LED, el brillo y los mensajes desde tu celular.

## Vista previa

<p align="center">
<img src="vista_previa/L14_Servidor_Web.png" alt="Servidor web desde el navegador" width="420">
</p>

## Qué vas a aprender

- Peticiones HTTP GET, rutas y parámetros
- Respuestas en JSON
- mDNS: entrar con `http://cyd.local`
- Página web dentro del programa

## Qué necesitas

- **Hardware:** La placa y un celular o PC en la misma red WiFi de 2.4 GHz.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L14_Servidor_Web.ino` en el Arduino IDE.
2. En la pestaña `secretos.h` escribe tu WiFi. No publiques ese archivo con tus datos reales.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L14_Servidor_Web.ino`](L14_Servidor_Web.ino) | Programa principal |
| [`L14_Servidor_Web.pptx`](L14_Servidor_Web.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |
| [`secretos.h`](secretos.h) | Tu WiFi y tu broker (plantilla con valores de ejemplo) |

## Ejercicios

1. Agrega a la página una tarjeta con la temperatura del DHT22.
2. Agrega la ruta "/pitido" que haga sonar la bocina.
3. Cambia los colores de la página web para que combinen con los de la pantalla.

[⬅️ Lección 13](../L13_WiFi_Hora) · [Índice del curso](../README.md) · [Lección 15 ➡️](../L15_MQTT)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
