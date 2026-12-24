# Programa 17 · Reloj por internet

**Nivel:** Avanzado

Reloj analógico y digital que obtiene la hora exacta de internet, con la fecha en español.

## Vista previa

<p align="center">
<img src="../docs/capturas/17_Reloj_NTP.png" alt="Reloj por internet" width="420">
</p>

## Qué muestra la pantalla

- Reloj de manecillas con segundero
- Hora digital, día y fecha

## Qué vas a aprender

- Conectarse a WiFi
- Obtener la hora con NTP
- Calcular la posición de las manecillas con seno y coseno

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Red WiFi de 2.4 GHz.
- **Librerías:** LovyanGFX.

> Escribe tu red y tu clave al inicio del programa, en `WIFI_RED` y `WIFI_CLAVE`. No publiques el archivo con tus datos reales. La zona horaria configurada es la del centro de México (`CST6`).

## Cómo usarlo

1. Abre `17_Reloj_NTP.ino` en Arduino IDE.
2. Escribe tu red y tu clave de WiFi al inicio del programa.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
5. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`17_Reloj_NTP.ino`](17_Reloj_NTP.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |
| [`Red40.h`](Red40.h) | Conexión a WiFi con avisos en pantalla |

## Retos

1. Cambia el reloj a formato de 12 horas.
2. Agrega una alarma que encienda el GPIO 2.
3. Baja el brillo de la pantalla durante la noche.

[⬅️ Programa 16](../16_Escaner_WiFi) · [Índice del proyecto](../README.md) · [Programa 18 ➡️](../18_Estacion_Clima)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
