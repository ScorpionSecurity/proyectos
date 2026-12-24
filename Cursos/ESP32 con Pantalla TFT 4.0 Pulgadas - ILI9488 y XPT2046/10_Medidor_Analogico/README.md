# Programa 10 · Medidor de aguja

**Nivel:** Intermedio

Muestra una señal analógica en un medidor de aguja con zonas de color, su porcentaje y su voltaje aproximado.

## Vista previa

<p align="center">
<img src="../docs/capturas/10_Medidor_Analogico.png" alt="Medidor de aguja" width="420">
</p>

## Qué muestra la pantalla

- Aguja que se mueve sin parpadeo
- Zonas verde, naranja y roja
- Porcentaje y voltaje aproximado

## Qué vas a aprender

- Leer el convertidor analógico
- Filtrar el ruido de una lectura
- Dibujar en memoria con un sprite y una paleta de colores

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Potenciómetro de 10 kΩ.
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| Extremo 1 | 3V3 |
| Centro | GPIO 34 |
| Extremo 2 | GND |

> El GPIO 34 no soporta más de 3.3 V.

## Cómo usarlo

1. Abre `10_Medidor_Analogico.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`10_Medidor_Analogico.ino`](10_Medidor_Analogico.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Cambia la escala para mostrar grados de 0 a 270.
2. Enciende el GPIO 2 cuando la aguja llegue a la zona roja.
3. Marca en el medidor el valor máximo alcanzado.

[⬅️ Programa 09](../09_Teclado_QWERTY) · [Índice del proyecto](../README.md) · [Programa 11 ➡️](../11_Grafica_Tiempo_Real)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
