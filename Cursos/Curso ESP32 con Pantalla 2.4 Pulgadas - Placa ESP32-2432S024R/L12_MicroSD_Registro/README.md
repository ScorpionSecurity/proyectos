# Lección 12 · microSD: registro de datos en CSV

**Nivel:** Avanzado

Convierte la placa en un registrador de datos que puedes abrir en Excel, Google Sheets o Python.

## Vista previa

<p align="center">
<img src="vista_previa/L12_MicroSD_Registro.png" alt="microSD: registro de datos en CSV" width="420">
</p>

## Qué vas a aprender

- Dos buses SPI (HSPI y VSPI)
- Abrir, escribir, leer y borrar archivos
- Formato CSV
- Cerrar el archivo para no perder datos

## Qué necesitas

- **Hardware:** microSD de hasta 32 GB en FAT32. Opcionales: DHT22 en CN1 (3.3V, IO22, GND) y potenciómetro de 10 kΩ en IO35 (P3).
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen, DHT sensor library, Adafruit Unified Sensor

## Cómo usarla

1. Abre `L12_MicroSD_Registro.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L12_MicroSD_Registro.ino`](L12_MicroSD_Registro.ino) | Programa principal |
| [`L12_MicroSD_Registro.pptx`](L12_MicroSD_Registro.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

## Ejercicios

1. Abre registro.csv en una hoja de cálculo y haz una gráfica de luz_adc.
2. Crea un archivo nuevo cada vez que se enciende: /registro_001.csv, /registro_002.csv... (usa SD.exists para encontrar el siguiente número).
3. Cuando tengas WiFi (lección 13), cambia la columna "ms" por la fecha y hora reales.

[⬅️ Lección 11](../L11_Panel_Pro_Sensores) · [Índice del curso](../README.md) · [Lección 13 ➡️](../L13_WiFi_Hora)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
