# Programa 07 · Cronómetro y temporizador

**Nivel:** Intermedio

Mide tiempo hacia arriba o hacia abajo. Al terminar el temporizador enciende una salida de aviso.

## Vista previa

<p align="center">
<img src="../docs/capturas/07_Cronometro_Temporizador.png" alt="Cronómetro y temporizador" width="420">
</p>

## Qué muestra la pantalla

- Dos modos: Cronometro y Temporizador
- Minutos, segundos y décimas
- Botones Iniciar, Pausar, Reiniciar y ajuste de 1 minuto

## Qué vas a aprender

- Medir tiempo con `millis()` sin detener el programa
- Pausar y continuar sin perder la cuenta
- Redibujar solo cuando cambia el dato

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** LED del GPIO 2 o un buzzer activo de 3.3 V y bajo consumo (opcional).
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| Aviso (+) | GPIO 2 |
| Aviso (-) | GND |

## Cómo usarlo

1. Abre `07_Cronometro_Temporizador.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`07_Cronometro_Temporizador.ino`](07_Cronometro_Temporizador.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Agrega ajuste de 10 segundos.
2. Guarda los tiempos de tres vueltas.
3. Haz que el aviso se apague solo a los 5 segundos.

[⬅️ Programa 06](../06_Calculadora) · [Índice del proyecto](../README.md) · [Programa 08 ➡️](../08_Teclado_PIN)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
