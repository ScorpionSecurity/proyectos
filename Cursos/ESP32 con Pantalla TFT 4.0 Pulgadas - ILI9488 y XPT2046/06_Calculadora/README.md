# Programa 06 · Calculadora

**Nivel:** Intermedio

Calculadora táctil con suma, resta, multiplicación, división, porcentaje y cambio de signo.

## Vista previa

<p align="center">
<img src="../docs/capturas/06_Calculadora.png" alt="Calculadora" width="420">
</p>

## Qué muestra la pantalla

- Teclado de 20 teclas
- Resultado y operación pendiente en la parte superior
- Aviso de Error al dividir entre cero

## Qué vas a aprender

- Generar botones con una matriz
- Convertir entre texto y número
- Guardar una operación pendiente

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

> Las operaciones se hacen en el orden en que se teclean: 2 + 3 x 4 da 20.

## Cómo usarlo

1. Abre `06_Calculadora.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`06_Calculadora.ino`](06_Calculadora.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Agrega la raíz cuadrada.
2. Agrega memoria con M+ y MR.
3. Haz que respete la jerarquía de operaciones.

[⬅️ Programa 05](../05_Mezclador_RGB) · [Índice del proyecto](../README.md) · [Programa 07 ➡️](../07_Cronometro_Temporizador)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
