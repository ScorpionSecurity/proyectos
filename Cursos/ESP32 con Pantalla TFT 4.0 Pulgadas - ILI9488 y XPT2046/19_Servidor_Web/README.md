# Programa 19 · Servidor web

**Nivel:** Avanzado

Convierte el ESP32 en una página web: desde tu celular prendes un LED y mandas mensajes a la pantalla.

## Vista previa

<p align="center">
<img src="../docs/capturas/19_Servidor_Web.png" alt="Servidor web" width="420">
</p>

## Qué muestra la pantalla

- Dirección que debes abrir en el navegador
- Último mensaje recibido
- Estado del LED y botón para cambiarlo

## Qué vas a aprender

- Crear rutas en un servidor web
- Recibir datos de un formulario
- Sincronizar la página y la pantalla

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Red WiFi de 2.4 GHz y un celular o computadora en la misma red. LED del GPIO 2.
- **Librerías:** LovyanGFX.

> Escribe tu red y tu clave al inicio del programa, en `WIFI_RED` y `WIFI_CLAVE`. No publiques el archivo con tus datos reales. La página no pide contraseña: úsala solo en tu red local.

## Cómo usarlo

1. Abre `19_Servidor_Web.ino` en Arduino IDE.
2. Escribe tu red y tu clave de WiFi al inicio del programa.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
5. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`19_Servidor_Web.ino`](19_Servidor_Web.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |
| [`Red40.h`](Red40.h) | Conexión a WiFi con avisos en pantalla |

## Retos

1. Agrega un control de brillo a la página.
2. Muestra en la página si el LED está encendido.
3. Agrega una contraseña con `servidor.authenticate()`.

[⬅️ Programa 18](../18_Estacion_Clima) · [Índice del proyecto](../README.md) · [Programa 20 ➡️](../20_Panel_MQTT)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
