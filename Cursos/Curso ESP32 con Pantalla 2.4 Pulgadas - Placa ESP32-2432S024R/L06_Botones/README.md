# Lección 6 · Botones táctiles profesionales

**Nivel:** Intermedio

Crea botones reutilizables que detectan presionar, mantener y soltar, y controla con ellos el LED RGB.

## Vista previa

<p align="center">
<img src="vista_previa/L06_Botones.png" alt="Botones táctiles profesionales" width="420">
</p>

## Qué vas a aprender

- `struct Boton` y arreglos de botones
- Máquina de estados del toque
- Anti-rebote y repetición al mantener
- Control de hardware real

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L06_Botones.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L06_Botones.ino`](L06_Botones.ino) | Programa principal |
| [`L06_Botones.pptx`](L06_Botones.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Agrega un botón "Reset" entre "-" y "+" (tendrás que mover el número).
2. Haz que el contador no pase de 0 a 99 y cambie de color al llegar a 99.
3. Cambia la acción para que ocurra al SOLTAR en lugar de al presionar. ¿Qué ventaja tiene eso si el usuario se arrepiente y desliza el dedo fuera?

[⬅️ Lección 5](../L05_Tactil) · [Índice del curso](../README.md) · [Lección 7 ➡️](../L07_Sensores_Placa)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
