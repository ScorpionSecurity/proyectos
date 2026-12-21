# Lección 13 · WiFi y hora exacta desde internet

**Nivel:** Avanzado

Conecta la placa a tu red sin bloquear el programa, muestra la señal y un reloj exacto por NTP.

## Vista previa

<p align="center">
<img src="vista_previa/L13_WiFi_Hora.png" alt="WiFi y hora exacta desde internet" width="420">
</p>

## Qué vas a aprender

- Conexión WiFi no bloqueante
- Intensidad de señal (RSSI)
- Fecha y hora con NTP y zona horaria
- Separar las contraseñas en `secretos.h`

## Qué necesitas

- **Hardware:** La placa y una red WiFi de 2.4 GHz.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L13_WiFi_Hora.ino` en el Arduino IDE.
2. En la pestaña `secretos.h` escribe tu WiFi. No publiques ese archivo con tus datos reales.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L13_WiFi_Hora.ino`](L13_WiFi_Hora.ino) | Programa principal |
| [`L13_WiFi_Hora.pptx`](L13_WiFi_Hora.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |
| [`secretos.h`](secretos.h) | Tu WiFi y tu broker (plantilla con valores de ejemplo) |

## Ejercicios

1. Aléjate del router con la placa y observa cómo cambian el RSSI y las barras.
2. Muestra la hora en formato de 12 horas con "a.m." y "p.m.".
3. Escanea las redes cercanas con WiFi.scanNetworks() y muéstralas en una lista.

[⬅️ Lección 12](../L12_MicroSD_Registro) · [Índice del curso](../README.md) · [Lección 14 ➡️](../L14_Servidor_Web)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
