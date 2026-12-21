# Lección 3 · Texto, fuentes y colores

**Nivel:** Principiante

Domina la alineación del texto y los valores que cambian sin parpadeo.

## Vista previa

<p align="center">
<img src="vista_previa/L03_Texto_Fuentes.png" alt="Texto, fuentes y colores" width="420">
</p>

## Qué vas a aprender

- Línea base de las FreeFonts
- Medir texto con `getTextBounds()`
- Alinear a la izquierda, al centro y a la derecha
- Dar formato a números con `snprintf()`

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L03_Texto_Fuentes.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L03_Texto_Fuentes.ino`](L03_Texto_Fuentes.ino) | Programa principal |
| [`L03_Texto_Fuentes.pptx`](L03_Texto_Fuentes.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Cambia FreeSansBold24pt7b por FreeSansBold18pt7b. ¿Cuántos píxeles mide ahora el texto? (Usa getTextBounds y Serial.printf para averiguarlo.)
2. Agrega una cuarta fila a la tabla: "Memoria" / "4 MB".
3. Crea una función textoIzqEnCaja() que alinee a la izquierda pero centrada verticalmente.

[⬅️ Lección 2](../L02_Orientacion_Color) · [Índice del curso](../README.md) · [Lección 4 ➡️](../L04_Graficos)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
