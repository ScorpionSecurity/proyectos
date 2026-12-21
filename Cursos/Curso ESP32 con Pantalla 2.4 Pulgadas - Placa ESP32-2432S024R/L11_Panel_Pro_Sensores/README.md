# Lección 11 · Proyecto final 1: Panel Pro con sensores

**Nivel:** Avanzado

Integra lo aprendido en una interfaz con pestañas, tarjetas en vivo, gráfica, brillo automático y ajustes persistentes.

## Vista previa

<table>
<tr><td align="center"><img src="vista_previa/L11_Panel_Pro_Sensores.png" alt="Pantalla principal" width="250"><br>Pantalla principal</td><td align="center"><img src="vista_previa/L11_Panel_Pro_Sensores_aj.png" alt="Ajustes" width="250"><br>Ajustes</td><td align="center"><img src="vista_previa/L11_Panel_Pro_Sensores_bri.png" alt="Brillo" width="250"><br>Brillo</td></tr>
<tr><td align="center"><img src="vista_previa/L11_Panel_Pro_Sensores_info.png" alt="Información" width="250"><br>Información</td><td align="center"><img src="vista_previa/L11_Panel_Pro_Sensores_luz.png" alt="Gráfica de luz" width="250"><br>Gráfica de luz</td><td align="center"><img src="vista_previa/L11_Panel_Pro_Sensores_sens.png" alt="Gráfica del sensor" width="250"><br>Gráfica del sensor</td></tr>
</table>

## Qué vas a aprender

- Navegación por pestañas
- Tarjetas y gráfica por sensor
- Ajustes que sobreviven al apagado
- Organizar un programa grande

## Qué necesitas

- **Hardware:** Opcionales: DHT22 en CN1 (3.3V, IO22, GND) y potenciómetro de 10 kΩ en IO35 (P3).
- **Librerías:** Adafruit ILI9341, Adafruit GFX Library, Adafruit BusIO, XPT2046_Touchscreen, DHT sensor library, Adafruit Unified Sensor

## Cómo usarla

1. Abre `L11_Panel_Pro_Sensores.ino` en el Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`L11_Panel_Pro_Sensores.ino`](L11_Panel_Pro_Sensores.ino) | Programa principal |
| [`L11_Panel_Pro_Sensores.pptx`](L11_Panel_Pro_Sensores.pptx) | Presentación de la lección |
| [`placa.h`](placa.h) | Pines y funciones de la placa |

[⬅️ Lección 10](../L10_Grafica_Tiempo_Real) · [Índice del curso](../README.md) · [Lección 12 ➡️](../L12_MicroSD_Registro)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
