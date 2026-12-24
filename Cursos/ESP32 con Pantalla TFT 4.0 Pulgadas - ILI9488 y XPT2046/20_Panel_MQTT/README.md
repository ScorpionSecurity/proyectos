# Programa 20 · Panel MQTT

**Nivel:** Avanzado

Panel de tres botones que publica y recibe mensajes MQTT, listo para conectarse con Node-RED o Home Assistant.

## Vista previa

<p align="center">
<img src="../docs/capturas/20_Panel_MQTT.png" alt="Panel MQTT" width="420">
</p>

## Qué muestra la pantalla

- Estado de la conexión y tema de tu ESP32
- Tres botones que publican ON u OFF
- Último mensaje recibido

## Qué vas a aprender

- Publicar y suscribirse a temas
- Reconectar sin detener el programa
- Identificar cada placa con su MAC

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Red WiFi de 2.4 GHz.
- **Librerías:** LovyanGFX; PubSubClient, de Nick O'Leary.

> Escribe tu red y tu clave al inicio del programa, en `WIFI_RED` y `WIFI_CLAVE`. No publiques el archivo con tus datos reales. Los botones publican en `pantalla40/ID/boton1` a `boton3`, y la pantalla muestra lo que llega a `pantalla40/ID/mensaje`. El ID aparece en la pantalla. El broker de ejemplo es público: úsalo solo para practicar.

## Cómo usarlo

1. Abre `20_Panel_MQTT.ino` en Arduino IDE.
2. Escribe tu red y tu clave de WiFi al inicio del programa.
3. Elige la placa **ESP32 Dev Module** y su puerto COM.
4. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
5. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`20_Panel_MQTT.ino`](20_Panel_MQTT.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |
| [`Red40.h`](Red40.h) | Conexión a WiFi con avisos en pantalla |

## Retos

1. Crea un tablero en Node-RED que muestre los tres botones.
2. Haz que un mensaje ON u OFF cambie el botón en la pantalla.
3. Usa tu propio broker con usuario y clave.

[⬅️ Programa 19](../19_Servidor_Web) · [Índice del proyecto](../README.md) · [Programa 21 ➡️](../21_Juego_Gato)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
