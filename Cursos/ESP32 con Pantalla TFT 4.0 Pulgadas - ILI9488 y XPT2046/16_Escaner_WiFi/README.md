# Programa 16 · Buscador de redes WiFi

**Nivel:** Intermedio

Busca las redes WiFi cercanas y muestra las 8 primeras con su canal, su señal y si piden clave. No se conecta a ninguna.

## Vista previa

<p align="center">
<img src="../docs/capturas/16_Escaner_WiFi.png" alt="Buscador de redes WiFi" width="420">
</p>

## Qué muestra la pantalla

- Nombre, canal y tipo de red
- Barras de señal
- Total de redes y botón Buscar

## Qué vas a aprender

- Buscar redes con `WiFi.scanNetworks()`
- Interpretar la señal en RSSI
- Mostrar listas

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Librerías:** LovyanGFX.

> El ESP32 solo ve redes de 2.4 GHz.

## Cómo usarlo

1. Abre `16_Escaner_WiFi.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`16_Escaner_WiFi.ino`](16_Escaner_WiFi.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Muestra la señal en dBm.
2. Agrega páginas para ver más de 8 redes.
3. Cuenta cuántas redes hay en cada canal.

[⬅️ Programa 15](../15_Explorador_microSD) · [Índice del proyecto](../README.md) · [Programa 17 ➡️](../17_Reloj_NTP)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
