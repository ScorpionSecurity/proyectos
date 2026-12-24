# Programa 02 · Calibrar y dibujar

**Nivel:** Principiante

Calibra el touch tocando las cuatro esquinas y convierte la pantalla en un pizarrón. La calibración queda guardada y la usan los demás programas.

## Vista previa

<p align="center">
<img src="../docs/capturas/02_Touch_Dibujar.png" alt="Calibrar y dibujar" width="420">
</p>

## Qué muestra la pantalla

- Calibración de 4 esquinas la primera vez
- Paleta de 7 colores y botón BORRAR en la parte superior
- Trazo continuo al deslizar la pluma

## Qué vas a aprender

- Convertir lecturas del touch en coordenadas de pantalla
- Guardar datos en la memoria del ESP32 con `Preferences`
- Unir puntos para formar un trazo

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

## Cómo usarlo

1. Abre `02_Touch_Dibujar.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Toca con la pluma cada esquina marcada para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`02_Touch_Dibujar.ino`](02_Touch_Dibujar.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |

## Retos

1. Agrega un botón para cambiar el grosor del trazo.
2. Agrega el color café a la paleta.
3. Muestra en una esquina las coordenadas del último toque.

[⬅️ Programa 01](../01_Prueba_Pantalla) · [Índice del proyecto](../README.md) · [Programa 03 ➡️](../03_Botones_Touch)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
