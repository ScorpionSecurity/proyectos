# Programa 13 · Panel de relevadores

**Nivel:** Intermedio

Controla cuatro salidas con interruptores en pantalla, como un panel de casa.

## Vista previa

<p align="center">
<img src="../docs/capturas/13_Panel_Relevadores.png" alt="Panel de relevadores" width="420">
</p>

## Qué muestra la pantalla

- Tarjetas Sala, Cocina, Patio y Bomba con su estado
- Botón Apagar todo

## Qué vas a aprender

- Manejar salidas activas en bajo
- Dibujar interruptores
- Dejar las salidas apagadas al iniciar

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Módulo de 4 relevadores.
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| IN1 | GPIO 4 |
| IN2 | GPIO 16 |
| IN3 | GPIO 17 |
| IN4 | GPIO 22 |
| VCC | 5V |
| GND | GND |

> **Precaución:** si conectas cargas de 127 V, desconecta la corriente antes de tocar los cables y pide ayuda a alguien con experiencia. Practica primero con 5 o 12 V.

## Cómo usarlo

1. Abre `13_Panel_Relevadores.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`13_Panel_Relevadores.ino`](13_Panel_Relevadores.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Cambia los nombres por los de tu casa.
2. Haz que la bomba se apague sola después de 1 minuto.
3. Pide confirmación antes de encender la bomba.

[⬅️ Programa 12](../12_Termometro_DHT22) · [Índice del proyecto](../README.md) · [Programa 14 ➡️](../14_Monitor_ESP32)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
