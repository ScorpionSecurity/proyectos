# Programa 04 · Menú con pantallas

**Nivel:** Intermedio

Organiza un proyecto en varias pantallas: un menú principal, cuatro secciones y un botón para volver.

## Vista previa

<p align="center">
<img src="../docs/capturas/04_Menu_Pantallas.png" alt="Menú con pantallas" width="420">
</p>

## Qué muestra la pantalla

- Menú con Estado, Colores, Brillo y Acerca
- Tiempo encendido y memoria libre en Estado
- Botón Menu para regresar

## Qué vas a aprender

- Manejar pantallas con un `enum` y un `switch`
- Guardar botones en un arreglo
- Reutilizar `Interfaz40.h`

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `04_Menu_Pantallas.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`04_Menu_Pantallas.ino`](04_Menu_Pantallas.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Agrega una quinta pantalla con tu nombre.
2. Haz que la pantalla Estado se actualice cada segundo.
3. Regresa al menú si nadie toca la pantalla en 30 segundos.

[⬅️ Programa 03](../03_Botones_Touch) · [Índice del proyecto](../README.md) · [Programa 05 ➡️](../05_Mezclador_RGB)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
