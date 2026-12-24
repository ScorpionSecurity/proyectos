# Programa 23 · Rompebloques

**Nivel:** Avanzado

Rompe los 50 bloques con la pelota. Tienes 3 vidas y cada nivel es más rápido.

## Vista previa

<p align="center">
<img src="../docs/capturas/23_Juego_Rompebloques.png" alt="Rompebloques" width="420">
</p>

## Qué muestra la pantalla

- Cinco filas de bloques de colores
- Barra que se mueve con la pluma
- Nivel, puntos y vidas

## Qué vas a aprender

- Mover un objeto con velocidad en X y Y
- Detectar choques
- Cambiar el ángulo del rebote según el punto de contacto

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `23_Juego_Rompebloques.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`23_Juego_Rompebloques.ino`](23_Juego_Rompebloques.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Haz que las filas de arriba valgan más puntos.
2. Agrega un bloque que regale una vida.
3. Haz la barra más pequeña en cada nivel.

[⬅️ Programa 22](../22_Juego_Viborita) · [Índice del proyecto](../README.md)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
