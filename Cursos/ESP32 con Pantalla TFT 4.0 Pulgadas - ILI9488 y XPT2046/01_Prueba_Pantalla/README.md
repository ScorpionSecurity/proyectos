# Programa 01 · Prueba de pantalla

**Nivel:** Principiante

Comprueba que la pantalla y el touch están bien conectados. Es el primer programa que debes subir: si funciona, el cableado está bien.

## Vista previa

<p align="center">
<img src="../docs/capturas/01_Prueba_Pantalla.png" alt="Prueba de pantalla" width="420">
</p>

## Qué muestra la pantalla

- Seis barras: rojo, verde, azul, amarillo, blanco y negro
- La lectura cruda del touch en X y Y mientras tocas; también sale en el Monitor Serie

## Qué vas a aprender

- Iniciar la pantalla con LovyanGFX
- Dibujar rectángulos y texto
- Leer el touch sin calibrar

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

> Si los colores no coinciden con su nombre o la pantalla queda blanca, revisa los [ajustes](../README.md#ajustes).

## Cómo usarlo

1. Abre `01_Prueba_Pantalla.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.

## Archivos

| Archivo | Contenido |
|---|---|
| [`01_Prueba_Pantalla.ino`](01_Prueba_Pantalla.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |

## Retos

1. Agrega dos barras con otros colores.
2. Anota la lectura cruda de cada esquina y compáralas.
3. Cambia `ROTACION` a 3 y observa qué cambia.

[Índice del proyecto](../README.md) · [Programa 02 ➡️](../02_Touch_Dibujar)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
