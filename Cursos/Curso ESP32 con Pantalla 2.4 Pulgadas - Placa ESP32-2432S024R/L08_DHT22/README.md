# Lección 8 · Sensor DHT22: temperatura y humedad

**Nivel:** Intermedio

Conecta tu primer sensor externo y muestra temperatura, humedad y sensación térmica, con manejo de errores.

## Vista previa

<table>
<tr><td align="center"><img src="vista_previa/L08_DHT22.png" alt="Pantalla principal" width="250"><br>Pantalla principal</td><td align="center"><img src="vista_previa/L08_DHT22_err.png" alt="Sin lectura del sensor" width="250"><br>Sin lectura del sensor</td></tr>
</table>

## Qué vas a aprender

- Usar la librería de un sensor
- Leer cada 2 s sin bloquear
- Detectar fallas con `isnan()`
- Índice de calor, mínimo y máximo

## Qué necesitas

- **Hardware:** DHT22 en CN1 (3.3V, IO22, GND).
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen, DHT sensor library, Adafruit Unified Sensor

## Cómo usarla

1. Abre `L08_DHT22.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L08_DHT22.ino`](L08_DHT22.ino) | Programa principal |
| [`L08_DHT22.pptx`](L08_DHT22.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Cambia el color de la tarjeta de temperatura según el valor (azul < 18 C, verde 18-28 C, rojo > 28 C).
2. Calcula el punto de rocío con la fórmula de Magnus y agrégalo.
3. Desconecta el cable DATA con la placa encendida. ¿Qué muestra la pantalla? ¿Y al volver a conectarlo?

[⬅️ Lección 7](../L07_Sensores_Placa) · [Índice del curso](../README.md) · [Lección 9 ➡️](../L09_Sensor_Analogico)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
