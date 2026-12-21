# Lección 1 · Hola Mundo en la pantalla

**Nivel:** Principiante

Enciende la pantalla, pinta el fondo, centra texto y actualiza un contador sin borrar toda la pantalla.

## Vista previa

<p align="center">
<img src="vista_previa/L01_Hola_Mundo.png" alt="Hola Mundo en la pantalla" width="420">
</p>

> El saludo del código está personalizado, por eso difiere de la vista previa. Cambia el texto en las líneas `textoEnCaja(...)` y pon tu nombre.

## Qué vas a aprender

- `placa.h`, la mini librería del curso
- Coordenadas de la pantalla (320 × 240)
- Colores RGB565 y FreeFonts
- Actualizar solo una zona

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L01_Hola_Mundo.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L01_Hola_Mundo.ino`](L01_Hola_Mundo.ino) | Programa principal |
| [`L01_Hola_Mundo.pptx`](L01_Hola_Mundo.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Escribe tu nombre en lugar de "ESP32 Activa".
2. Cambia C_FONDO por rgb(120, 0, 60). ¿Qué color obtienes?
3. Quita la línea tft.fillRect(...) del loop. ¿Qué pasa con los números y por qué?
4. Si el texto sale de lado, en espejo o con colores raros, ve a la lección 2.

[⬅️ Lección 0](../L00_Blink_RGB) · [Índice del curso](../README.md) · [Lección 2 ➡️](../L02_Orientacion_Color)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
