# Lección 7 · Sensores y actuadores de la placa

**Nivel:** Intermedio

Usa el sensor de luz, el brillo automático con PWM, un deslizador táctil y los tonos de la bocina.

## Vista previa

<p align="center">
<img src="vista_previa/L07_Sensores_Placa.png" alt="Sensores y actuadores de la placa" width="420">
</p>

## Qué vas a aprender

- ADC, filtro EMA y auto-rango
- Brillo con PWM
- Modos AUTO y MANUAL
- Tonos con LEDC en GPIO26

## Qué necesitas

- **Hardware:** Solo la placa. Opcional: bocina en el conector SPK.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L07_Sensores_Placa.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L07_Sensores_Placa.ino`](L07_Sensores_Placa.ino) | Programa principal |
| [`L07_Sensores_Placa.pptx`](L07_Sensores_Placa.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Cambia el 0.15 del filtro por 0.5 y por 0.02. ¿Qué pasa con la rapidez y el ruido?
2. Guarda el modo y el brillo manual en Preferences para que no se pierdan.
3. Agrega una alarma: si la luz baja de 10 %, suena un bip cada 2 segundos.

[⬅️ Lección 6](../L06_Botones) · [Índice del curso](../README.md) · [Lección 8 ➡️](../L08_DHT22)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
