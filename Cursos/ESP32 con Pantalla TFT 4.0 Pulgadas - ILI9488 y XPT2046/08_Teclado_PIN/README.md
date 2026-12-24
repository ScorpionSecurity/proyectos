# Programa 08 · Teclado con PIN

**Nivel:** Intermedio

Control de acceso con PIN de 4 dígitos. Si es correcto, activa una salida durante 3 segundos; tras 3 errores se bloquea 10 segundos.

## Vista previa

<p align="center">
<img src="../docs/capturas/08_Teclado_PIN.png" alt="Teclado con PIN" width="420">
</p>

## Qué muestra la pantalla

- Teclado numérico
- Puntos en lugar de los números escritos
- Mensajes de acceso, error y bloqueo

## Qué vas a aprender

- Validar datos escritos por el usuario
- Contar intentos y bloquear
- Activar una salida por tiempo limitado

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Módulo de relevador (opcional).
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| IN | GPIO 4 |
| VCC | 5V |
| GND | GND |

> El programa activa la salida con nivel alto. Es un ejemplo didáctico, no una cerradura de seguridad: cambia el PIN antes de usarlo y no lo publiques.

## Cómo usarlo

1. Abre `08_Teclado_PIN.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`08_Teclado_PIN.ino`](08_Teclado_PIN.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Permite cambiar el PIN desde la pantalla y guárdalo con `Preferences`.
2. Muestra cuántos intentos quedan.
3. Agrega un segundo usuario con otro PIN.

[⬅️ Programa 07](../07_Cronometro_Temporizador) · [Índice del proyecto](../README.md) · [Programa 09 ➡️](../09_Teclado_QWERTY)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
