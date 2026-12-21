# Lección 9 · Sensor analógico, indicador y alarma

**Nivel:** Intermedio

Lee un voltaje, muéstralo en un indicador de aguja y dispara una alarma con umbral ajustable.

## Vista previa

<p align="center">
<img src="vista_previa/L09_Sensor_Analogico.png" alt="Sensor analógico, indicador y alarma" width="420">
</p>

## Qué vas a aprender

- `analogReadMilliVolts()` y filtro EMA
- Alarma con histéresis
- Arcos y agujas con seno y coseno
- Umbral ajustable en pantalla

## Qué necesitas

- **Hardware:** Potenciómetro de 10 kΩ en IO35 (P3). Opcional: bocina.
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen

## Cómo usarla

1. Abre `L09_Sensor_Analogico.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L09_Sensor_Analogico.ino`](L09_Sensor_Analogico.ino) | Programa principal |
| [`L09_Sensor_Analogico.pptx`](L09_Sensor_Analogico.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Convierte el voltaje a otra unidad (por ejemplo, 0-3300 mV -> 0-50 C).
2. Agrega marcas cada 10 % en la escala del indicador.
3. Guarda el umbral en Preferences para que no se pierda al apagar.

[⬅️ Lección 8](../L08_DHT22) · [Índice del curso](../README.md) · [Lección 10 ➡️](../L10_Grafica_Tiempo_Real)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
