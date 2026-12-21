# Lección 2 · Orientación y color de la pantalla

**Nivel:** Principiante

Un asistente con el botón BOOT deja la pantalla derecha y con los colores correctos en tu placa, y lo guarda para las demás lecciones.

## Vista previa

<table>
<tr><td align="center"><img src="vista_previa/L02_Orientacion_Color.png" alt="Pantalla principal" width="250"><br>Pantalla principal</td><td align="center"><img src="vista_previa/L02_Orientacion_Color_a.png" alt="Paso 1: orientación" width="250"><br>Paso 1: orientación</td><td align="center"><img src="vista_previa/L02_Orientacion_Color_b.png" alt="Paso 2: color" width="250"><br>Paso 2: color</td></tr>
</table>

## Qué vas a aprender

- Registro MADCTL y sus bits MY, MX, MV y BGR
- 8 orientaciones y 4 modos de color
- Guardar ajustes en flash con `Preferences`

## Qué necesitas

- **Hardware:** Solo la placa y su cable USB de datos.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L02_Orientacion_Color.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L02_Orientacion_Color.ino`](L02_Orientacion_Color.ino) | Programa principal |
| [`L02_Orientacion_Color.pptx`](L02_Orientacion_Color.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Anota el valor MADCTL de tu placa y compáralo con el de un compañero.
2. Calcula a mano qué valor tendría MADCTL con MY=1, MX=0, MV=1.
3. En placa.h, aplicarPantalla() usa "oriBase ^ 0xC0" para girar 180°. Explica por qué invertir MX y MY a la vez equivale a girar 180°.

[⬅️ Lección 1](../L01_Hola_Mundo) · [Índice del curso](../README.md) · [Lección 3 ➡️](../L03_Texto_Fuentes)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
