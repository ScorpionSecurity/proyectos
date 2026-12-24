# Programa 11 · Gráfica en tiempo real

**Nivel:** Intermedio

Osciloscopio sencillo para señales lentas: grafica el voltaje del GPIO 34 mientras cambia.

## Vista previa

<p align="center">
<img src="../docs/capturas/11_Grafica_Tiempo_Real.png" alt="Gráfica en tiempo real" width="420">
</p>

## Qué muestra la pantalla

- Gráfica con cuadrícula de 0 a 3.3 V
- Botón Pausa y botón Velocidad con 3 opciones
- Voltaje actual en números

## Qué vas a aprender

- Guardar un historial en un arreglo
- Convertir una lectura en una posición de pantalla
- Actualizar una gráfica sin parpadeo

## Qué necesitas

- **Base:** ESP32 y pantalla conectados según el [diagrama general](../README.md#conexiones).
- **Además:** Potenciómetro de 10 kΩ o un sensor analógico de 0 a 3.3 V.
- **Librerías:** LovyanGFX.

### Conexión adicional

| Componente | ESP32 |
|---|---|
| Extremo 1 | 3V3 |
| Centro o señal | GPIO 34 |
| Extremo 2 | GND |

> El GPIO 34 no soporta más de 3.3 V.

## Cómo usarlo

1. Abre `11_Grafica_Tiempo_Real.ino` en Arduino IDE.
2. Elige la placa **ESP32 Dev Module** y su puerto COM.
3. Presiona **Subir** y abre el Monitor Serie a 115200 baudios.
4. Si es la primera vez que usas el touch, toca las 4 esquinas marcadas para calibrar.

Para repetir la calibración, pulsa **BOOT** con el programa ya corriendo.

## Archivos

| Archivo | Contenido |
|---|---|
| [`11_Grafica_Tiempo_Real.ino`](11_Grafica_Tiempo_Real.ino) | Programa principal |
| [`Pantalla40.h`](Pantalla40.h) | Pines, configuración de la pantalla y calibración |
| [`Interfaz40.h`](Interfaz40.h) | Colores, botones y detección de toques |

## Retos

1. Muestra el valor mínimo y el máximo de la gráfica.
2. Dibuja una línea de alarma y cambia el color al pasarla.
3. Grafica dos señales con colores distintos.

[⬅️ Programa 10](../10_Medidor_Analogico) · [Índice del proyecto](../README.md) · [Programa 12 ➡️](../12_Termometro_DHT22)

---

**Aprendamos con Scorpion Security** · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
