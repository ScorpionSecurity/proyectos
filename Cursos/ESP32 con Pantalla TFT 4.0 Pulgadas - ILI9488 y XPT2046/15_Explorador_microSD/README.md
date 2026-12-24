# Programa 15 · Explorador de microSD

**Nivel:** Avanzado

Lista los archivos de una microSD y abre imágenes y textos. Usa la ranura que ya trae la pantalla.

## Vista previa

<p align="center">
<img src="../docs/capturas/15_Explorador_microSD.png" alt="Explorador de microSD" width="420">
</p>

## Qué muestra la pantalla

- Hasta 60 archivos, 6 por página
- Imágenes JPG, BMP y PNG, y archivos TXT
- Un toque sobre el archivo abierto regresa a la lista

## Qué vas a aprender

- Leer archivos de una microSD
- Usar un segundo bus SPI
- Mostrar imágenes

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** microSD en FAT32 y 4 pines soldados en el conector SD de la pantalla.
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| SD_CS | GPIO 22 |
| SD_MOSI | GPIO 13 |
| SD_MISO | GPIO 32 |
| SD_SCK | GPIO 14 |

> Solo lee la carpeta principal de la tarjeta. Usa imágenes de 480 x 320 o menos y JPG normal, no progresivo.

## Cómo usarlo

1. Abre `15_Explorador_microSD.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`15_Explorador_microSD.ino`](15_Explorador_microSD.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Haz una presentación que cambie de imagen cada 5 segundos.
2. Muestra el tamaño de cada archivo.
3. Permite entrar a las carpetas.

[⬅️ Programa 14](../14_Monitor_ESP32) · [Índice del proyecto](../README.md) · [Programa 16 ➡️](../16_Escaner_WiFi)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
