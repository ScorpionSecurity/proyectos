# Lección 4 · Gráficos, íconos y animación

**Nivel:** Principiante

Dibuja íconos solo con figuras y anima una pelota sin parpadeo con un lienzo en memoria.

## Vista previa

<p align="center">
<img src="vista_previa/L04_Graficos.png" alt="Gráficos, íconos y animación" width="420">
</p>

## Qué vas a aprender

- Primitivas de Adafruit GFX
- Funciones con parámetros para crear íconos
- Barra de progreso
- Animación con `GFXcanvas16`

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L04_Graficos.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L04_Graficos.ino`](L04_Graficos.ino) | Programa principal |
| [`L04_Graficos.pptx`](L04_Graficos.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Diseña tu propio ícono (una nube, un candado, un foco...).
2. Agrega una segunda pelota de otro color dentro del mismo lienzo.
3. Experimento: dibuja la pelota directo con tft (borrando con fillRect y dibujando con fillCircle) y compara el parpadeo con la versión del lienzo.

[⬅️ Lección 3](../L03_Texto_Fuentes) · [Índice del curso](../README.md) · [Lección 5 ➡️](../L05_Tactil)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
