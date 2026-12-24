# Programa 05 · Mezclador RGB

**Nivel:** Intermedio

Forma cualquier color moviendo tres barras y obtén su código hexadecimal. Si conectas un LED RGB, se ilumina con el mismo color.

## Vista previa

<p align="center">
<img src="../docs/capturas/05_Mezclador_RGB.png" alt="Mezclador RGB" width="420">
</p>

## Qué muestra la pantalla

- Barras deslizables R, G y B, de 0 a 255
- Muestra del color y su código, por ejemplo `#FF7800`

## Qué vas a aprender

- Leer el arrastre de la pluma
- Combinar rojo, verde y azul
- Generar PWM con `analogWrite()`

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** LED RGB de cátodo común y 3 resistencias de 220 Ω (opcional).
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| Rojo | GPIO 4 |
| Verde | GPIO 16 |
| Azul | GPIO 17 |
| Común | GND |

## Cómo usarlo

1. Abre `05_Mezclador_RGB.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`05_Mezclador_RGB.ino`](05_Mezclador_RGB.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Agrega botones con tres colores favoritos.
2. Adapta el programa a un LED de ánodo común.
3. Muestra también el porcentaje de cada color.

[⬅️ Programa 04](../04_Menu_Pantallas) · [Índice del proyecto](../README.md) · [Programa 06 ➡️](../06_Calculadora)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
