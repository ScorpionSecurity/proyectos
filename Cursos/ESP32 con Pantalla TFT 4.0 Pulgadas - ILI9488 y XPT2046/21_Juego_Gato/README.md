# Programa 21 · Juego del gato

**Nivel:** Avanzado

Juega gato contra el ESP32. Analiza todas las jugadas posibles, así que lo mejor que puedes lograr es un empate.

## Vista previa

<p align="center">
<img src="../docs/capturas/21_Juego_Gato.png" alt="Juego del gato" width="420">
</p>

## Qué muestra la pantalla

- Tablero de 3 x 3; tú eres la X
- Marcador de ganadas, perdidas y empates
- Botón Nuevo

## Qué vas a aprender

- Representar un tablero con un arreglo
- Detectar un ganador
- Algoritmo minimax con recursividad

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

> Para que el ESP32 juegue al azar y puedas ganar, cambia `FACIL` a `true`.

## Cómo usarlo

1. Abre `21_Juego_Gato.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`21_Juego_Gato.ino`](21_Juego_Gato.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Agrega un modo para dos jugadores.
2. Dibuja una línea sobre las tres fichas ganadoras.
3. Haz que el ESP32 empiece en juegos alternados.

[⬅️ Programa 20](../20_Panel_MQTT) · [Índice del proyecto](../README.md) · [Programa 22 ➡️](../22_Juego_Viborita)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
