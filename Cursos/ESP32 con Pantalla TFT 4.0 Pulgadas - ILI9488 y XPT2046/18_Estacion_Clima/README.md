# Programa 18 · Estación del clima

**Nivel:** Avanzado

Consulta el clima actual de tu ciudad en Open-Meteo y lo actualiza cada 15 minutos.

## Vista previa

<p align="center">
<img src="../docs/capturas/18_Estacion_Clima.png" alt="Estación del clima" width="420">
</p>

## Qué muestra la pantalla

- Temperatura, estado del cielo e ícono
- Humedad, viento, mínima y máxima del día
- Botón Actualizar

## Qué vas a aprender

- Consultar una API web
- Leer una respuesta en JSON
- Manejar errores de conexión

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Red WiFi de 2.4 GHz.
- **Librerías:** LovyanGFX; ArduinoJson, de Benoit Blanchon (versión 7).

> Escribe tu red y tu clave al inicio del programa, en `WIFI_RED` y `WIFI_CLAVE`. No publiques el archivo con tus datos reales. Cambia `CIUDAD`, `LATITUD` y `LONGITUD` por las tuyas. Open-Meteo no pide registro y es gratis para uso no comercial.

## Cómo usarlo

1. Abre `18_Estacion_Clima.ino` en Arduino IDE.
2. Escribe tu red y tu clave de WiFi al inicio del programa.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
5. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`18_Estacion_Clima.ino`](18_Estacion_Clima.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |
| [`Red40.h`](Red40.h) | Conexión a WiFi con avisos en pantalla |

## Retos

1. Agrega el pronóstico de mañana.
2. Agrega un botón para cambiar entre dos ciudades.
3. Muestra la hora de la última actualización.

[⬅️ Programa 17](../17_Reloj_NTP) · [Índice del proyecto](../README.md) · [Programa 19 ➡️](../19_Servidor_Web)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
