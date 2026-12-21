# Lección 5 · El táctil: calibración y app de dibujo

**Nivel:** Intermedio

Entiende el táctil resistivo, calíbralo con 3 puntos y úsalo para dibujar con el lápiz.

## Vista previa

<p align="center">
<img src="vista_previa/L05_Tactil.png" alt="El táctil: calibración y app de dibujo" width="420">
</p>

## Qué vas a aprender

- Lectura cruda y lectura en píxeles
- Calibración guardada en flash
- Promediar lecturas para reducir ruido
- Detectar qué zona se tocó (hit test)

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L05_Tactil.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L05_Tactil.ino`](L05_Tactil.ino) | Programa principal |
| [`L05_Tactil.pptx`](L05_Tactil.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Agrega dos botones "+" y "-" para cambiar el grosor del pincel.
2. Dibuja con el dedo y luego con el lápiz. ¿Cuál es más preciso y por qué?
3. Toca las 4 esquinas y anota las lecturas crudas. ¿Los ejes están invertidos o cruzados en tu placa?

[⬅️ Lección 4](../L04_Graficos) · [Índice del curso](../README.md) · [Lección 6 ➡️](../L06_Botones)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
