# Programa 03 · Botones táctiles

**Nivel:** Principiante

Prende y apaga el LED de la placa y cambia el brillo de la pantalla con botones. Es la base de cualquier panel de control.

## Vista previa

<p align="center">
<img src="../docs/capturas/03_Botones_Touch.png" alt="Botones táctiles" width="420">
</p>

## Qué muestra la pantalla

- Botón que cambia entre LED ENCENDIDO y LED APAGADO
- Botones - y + para el brillo, con su porcentaje

## Qué vas a aprender

- Crear un botón con una estructura
- Actuar una sola vez por toque
- Controlar una salida digital y la luz de fondo

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** LED del GPIO 2, integrado en muchas placas DevKit. Si la tuya no lo trae, conecta uno con resistencia de 220 Ω.
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `03_Botones_Touch.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`03_Botones_Touch.ino`](03_Botones_Touch.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |

## Retos

1. Agrega un segundo botón para otra salida.
2. Haz que el LED parpadee mientras esté encendido, sin usar `delay()` largos.
3. Guarda el brillo con `Preferences` para que no se pierda al apagar.

[⬅️ Programa 02](../02_Touch_Dibujar) · [Índice del proyecto](../README.md) · [Programa 04 ➡️](../04_Menu_Pantallas)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
