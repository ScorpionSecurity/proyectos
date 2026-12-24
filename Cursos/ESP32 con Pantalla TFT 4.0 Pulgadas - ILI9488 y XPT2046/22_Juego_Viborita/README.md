# Programa 22 · Viborita

**Nivel:** Avanzado

El juego clásico: come manzanas, crece y no choques. Cada manzana acelera el juego y el récord se conserva al apagar.

## Vista previa

<p align="center">
<img src="../docs/capturas/22_Juego_Viborita.png" alt="Viborita" width="420">
</p>

## Qué muestra la pantalla

- Tablero de 20 x 17 cuadros
- Flechas de control
- Puntos y récord

## Qué vas a aprender

- Mover un juego por pasos con `millis()`
- Guardar el cuerpo de la viborita en arreglos
- Conservar el récord con `Preferences`

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `22_Juego_Viborita.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`22_Juego_Viborita.ino`](22_Juego_Viborita.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Haz que la viborita atraviese las paredes.
2. Agrega una manzana dorada que valga 5 puntos.
3. Agrega un botón de pausa.

[⬅️ Programa 21](../21_Juego_Gato) · [Índice del proyecto](../README.md) · [Programa 23 ➡️](../23_Juego_Rompebloques)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
