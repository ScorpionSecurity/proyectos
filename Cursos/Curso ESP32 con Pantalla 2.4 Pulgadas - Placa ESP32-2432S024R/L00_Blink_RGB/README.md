# Lección 0 · Blink RGB: el Hola Mundo del hardware

**Nivel:** Principiante

Comprueba que la placa, el cable y el Arduino IDE funcionan encendiendo el LED RGB en una secuencia de colores, sin usar `delay()`.

## Vista previa

<p align="center">
<img src="vista_previa/L00_Blink_RGB.png" alt="Blink RGB: el Hola Mundo del hardware" width="420">
</p>

## Qué vas a aprender

- `setup()`, `loop()` y pines de salida
- LED de ánodo común: enciende con `LOW`
- Medir el tiempo con `millis()` sin bloquear
- Mensajes en el Monitor Serie

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Ninguna extra: solo el núcleo **esp32** de Espressif.

## Cómo usarla

1. Abre `L00_Blink_RGB.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L00_Blink_RGB.ino`](L00_Blink_RGB.ino) | Programa principal |
| [`L00_Blink_RGB.pptx`](L00_Blink_RGB.pptx) | Presentación de la lección |

## Ejercicios

1. Cambia INTERVALO_MS a 200 y a 2000. ¿Qué cambia?
2. Agrega un octavo estado "apagado" {0,0,0} a la tabla.
3. Verifica tu placa: la secuencia correcta es rojo, verde, azul, amarillo, cian, magenta y blanco. Si el amarillo se ve magenta, intercambia los pines del verde y el azul.
4. Reescribe loop() usando delay(INTERVALO_MS). Explica por qué esa versión no podría, al mismo tiempo, leer un botón con rapidez.

[⬅️ Presentación](../00_Presentacion_del_Curso) · [Índice del curso](../README.md) · [Lección 1 ➡️](../L01_Hola_Mundo)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
