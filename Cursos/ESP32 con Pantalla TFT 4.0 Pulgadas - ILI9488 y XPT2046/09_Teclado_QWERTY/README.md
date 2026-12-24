# Programa 09 · Teclado QWERTY

**Nivel:** Intermedio

Teclado completo en pantalla para escribir hasta 60 caracteres y enviarlos al Monitor Serie. Sirve para pedir nombres o claves en otros proyectos.

## Vista previa

<p align="center">
<img src="../docs/capturas/09_Teclado_QWERTY.png" alt="Teclado QWERTY" width="420">
</p>

## Qué muestra la pantalla

- Letras, números, punto y arroba
- Tecla `^` para mayúsculas y `<` para borrar
- Campo de texto de dos renglones

## Qué vas a aprender

- Calcular qué tecla se tocó con divisiones
- Manejar cadenas `String`
- Enviar datos por el puerto serie

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `09_Teclado_QWERTY.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`09_Teclado_QWERTY.ino`](09_Teclado_QWERTY.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Agrega una tecla con guion y otra con coma.
2. Haz que las mayúsculas se desactiven después de una letra.
3. Oculta el texto con asteriscos para usarlo como campo de clave.

[⬅️ Programa 08](../08_Teclado_PIN) · [Índice del proyecto](../README.md) · [Programa 10 ➡️](../10_Medidor_Analogico)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
