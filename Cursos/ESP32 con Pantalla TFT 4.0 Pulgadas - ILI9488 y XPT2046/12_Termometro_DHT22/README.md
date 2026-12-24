# Programa 12 · Temperatura y humedad con DHT22

**Nivel:** Intermedio

Lee un sensor DHT22 y muestra temperatura, humedad y los valores mínimo y máximo desde que encendió.

## Vista previa

<p align="center">
<img src="../docs/capturas/12_Termometro_DHT22.png" alt="Temperatura y humedad con DHT22" width="420">
</p>

## Qué muestra la pantalla

- Tarjetas de temperatura y humedad
- Mínima y máxima registradas
- Aviso si el sensor no responde

## Qué vas a aprender

- Usar la librería de un sensor
- Leer cada 2.5 segundos sin detener el programa
- Detectar fallas con `isnan()`

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Sensor DHT22 o DHT11.
- **Librerías:** LovyanGFX; DHT sensor library y Adafruit Unified Sensor, ambas de Adafruit.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 21 |
| GND | GND |

> Si usas DHT11, cambia `TIPO_SENSOR`. Si el sensor viene sin placa, agrega una resistencia de 10 kΩ entre DATA y 3V3.

## Cómo usarlo

1. Abre `12_Termometro_DHT22.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`12_Termometro_DHT22.ino`](12_Termometro_DHT22.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Cambia el color de la tarjeta según la temperatura.
2. Agrega la sensación térmica con `computeHeatIndex()`.
3. Agrega un botón para reiniciar la mínima y la máxima.

[⬅️ Programa 11](../11_Grafica_Tiempo_Real) · [Índice del proyecto](../README.md) · [Programa 13 ➡️](../13_Panel_Relevadores)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
