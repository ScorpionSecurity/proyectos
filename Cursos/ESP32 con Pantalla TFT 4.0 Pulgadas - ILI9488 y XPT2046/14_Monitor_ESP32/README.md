# Programa 14 · Monitor del ESP32

**Nivel:** Principiante

Muestra la información de tu placa: modelo del chip, velocidad, memoria y tiempo encendido.

## Vista previa

<p align="center">
<img src="../docs/capturas/14_Monitor_ESP32.png" alt="Monitor del ESP32" width="420">
</p>

## Qué muestra la pantalla

- Modelo, núcleos, frecuencia, flash y tamaño del programa
- RAM libre, mínima registrada y tiempo encendido
- Barra de RAM usada

## Qué vas a aprender

- Consultar datos del sistema con `ESP`
- Separar los datos fijos de los que cambian
- Vigilar la memoria de un proyecto

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `14_Monitor_ESP32.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`14_Monitor_ESP32.ino`](14_Monitor_ESP32.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Cambia el color de la barra si la RAM usada pasa de 80 %.
2. Agrega la dirección MAC.
3. Agrega un botón para reiniciar la placa con `ESP.restart()`.

[⬅️ Programa 13](../13_Panel_Relevadores) · [Índice del proyecto](../README.md) · [Programa 15 ➡️](../15_Explorador_microSD)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
