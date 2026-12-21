# Lección 10 · Gráfica en tiempo real

**Nivel:** Intermedio

Grafica dos señales en vivo con cuadrícula y estadísticas, sin parpadeo.

## Vista previa

<p align="center">
<img src="vista_previa/L10_Grafica_Tiempo_Real.png" alt="Gráfica en tiempo real" width="420">
</p>

## Qué vas a aprender

- Búfer circular
- Escalar datos a píxeles
- Lienzo en memoria
- Mínimo, máximo, promedio y pausa táctil

## Qué necesitas

- **Hardware:** La placa. Opcional: potenciómetro de 10 kΩ en IO35 (P3).
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L10_Grafica_Tiempo_Real.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L10_Grafica_Tiempo_Real.ino`](L10_Grafica_Tiempo_Real.ino) | Programa principal |
| [`L10_Grafica_Tiempo_Real.pptx`](L10_Grafica_Tiempo_Real.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Cambia el muestreo a 500 ms. ¿Cuántos segundos de historia caben ahora?
2. Agrega un botón para elegir qué serie mostrar (luz, IO35 o ambas).
3. Grafica la temperatura del DHT22 (lección 8) con su propia escala.

[⬅️ Lección 9](../L09_Sensor_Analogico) · [Índice del curso](../README.md) · [Lección 11 ➡️](../L11_Panel_Pro_Sensores)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
