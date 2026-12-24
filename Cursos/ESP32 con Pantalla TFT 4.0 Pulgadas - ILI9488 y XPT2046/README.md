# ESP32 con Pantalla Táctil TFT de 4.0" · ILI9488 y XPT2046

**23 programas en español** para usar una pantalla TFT SPI táctil de 4.0" (480 x 320) con un ESP32 normal en Arduino IDE. Empiezan con la prueba de la pantalla y llegan a sensores, WiFi, MQTT y juegos. Incluye código comentado, diagrama de conexiones, capturas y presentación.

> Creado por **Marco Sánchez · Scorpion Security** para el canal [Aprendamos con Scorpion Security](https://www.youtube.com/@AprendamosconScorpionSecurity).

<p align="center">
<img src="docs/capturas/17_Reloj_NTP.png" alt="Reloj por internet" width="260"> <img src="docs/capturas/13_Panel_Relevadores.png" alt="Panel de relevadores" width="260"> <img src="docs/capturas/21_Juego_Gato.png" alt="Juego del gato" width="260">
</p>

**[Ver la presentación (PDF)](Presentacion.pdf)** · [Conexiones](#conexiones) · [Librerías](#librerías) · [Programas](#programas) · [Si algo falla](#si-algo-falla)

## Qué se hizo

El punto de partida fue una pantalla roja de 4.0" con 14 pines y un ESP32 normal. El trabajo se hizo en este orden:

1. **Identificar los pines.** Unos manejan la imagen y otros el touch, que es un chip aparte (XPT2046).
2. **Definir el cableado.** La imagen y el touch comparten el bus SPI, así que GPIO 23 y GPIO 18 llevan dos cables. Cada parte tiene su propio pin de selección (CS y T_CS).
3. **Elegir la librería.** Se usó LovyanGFX porque la configuración va dentro del proyecto y no hay que editar archivos de la librería.
4. **Probar y calibrar.** El programa 01 comprueba el cableado. El 02 calibra el touch y guarda el resultado en la memoria del ESP32.
5. **Separar las piezas comunes.** Botones, colores, encabezados y conexión WiFi quedaron en archivos que se reutilizan.
6. **Crear los programas.** Cada uno enseña algo distinto y sirve de base para otro proyecto.

### Detalles técnicos que se cuidaron

| Qué puede pasar | Cómo se resolvió |
|---|---|
| En muchos módulos el pin SDO de la pantalla interfiere con el touch | SDO se deja sin conectar; solo se usa T_OUT |
| `VSPI_HOST` ya no existe en el núcleo ESP32 4.0.0 | Se usa `SPI3_HOST`, que es el mismo bus |
| La imagen parpadea al redibujar | El reloj, el medidor y la gráfica se dibujan en memoria (sprite) y se mandan completos |
| Los sprites de 8 bits cambian el color del fondo | En el reloj y el medidor se usa una paleta de 4 bits con los colores exactos y menos memoria |
| Un solo toque se detecta varias veces | `toqueNuevo()` responde una sola vez por toque |

### Estado

Los 23 programas compilan sin errores con el núcleo esp32 4.0.0 y se ejecutaron en un simulador con la misma librería gráfica. De ahí salen las capturas; los datos de sensores, redes y clima que muestran son de ejemplo. Falta documentar la prueba en la pantalla física.

## Estructura

```
├── README.md                Explicación general
├── Presentacion.pdf         Presentación de 16 diapositivas
├── actualizar_config.bat    Copia los ajustes de pantalla a todos los programas
├── docs/                    Diagrama de conexiones y capturas
├── 01 a 03                  Primeros pasos
├── 04 a 09                  Interfaz táctil
├── 10 a 15                  Sensores y control
├── 16 a 20                  WiFi e IoT
└── 21 a 23                  Juegos
```

## Cómo está organizado el código

| Archivo | Para qué sirve | Programas |
|---|---|---|
| `NN_Nombre.ino` | El programa. Al inicio explica qué hace y su cableado extra | Todos |
| `README.md` | Descripción, conexiones, instrucciones y retos del programa | Todos |
| `Pantalla40.h` | Pines, configuración de la pantalla y calibración del touch | Todos |
| `Interfaz40.h` | Colores, botones, encabezado y detección de toques | 04 al 23 |
| `Red40.h` | Conexión a WiFi con avisos en pantalla | 17 al 20 |

Cada carpeta trae su copia de estos archivos para que se pueda abrir sola en Arduino IDE. Si cambias `Pantalla40.h` en `01_Prueba_Pantalla`, ejecuta `actualizar_config.bat` (Windows) para copiarlo a las demás.

Con esas piezas, un programa con un botón queda así:

```cpp
#include "Interfaz40.h"

Pantalla40 tft;
const Boton SALUDO = {140, 130, 200, 70, "Saludar", C_VERDE};

void setup() {
  iniciarTodo(tft);                 // Pantalla, touch y calibracion
  encabezado(tft, "Mi programa");
  SALUDO.dibujar(tft);
}

void loop() {
  int32_t x, y;
  if (toqueNuevo(tft, x, y) && SALUDO.contiene(x, y)) Serial.println("Hola!");
  delay(10);
}
```

## Materiales

| Material | Programas | ¿Necesario? |
|---|---|---|
| ESP32 DevKit normal (no S3 ni C3) y cable USB de datos | Todos | Sí |
| Pantalla TFT SPI de 4.0" 480 x 320 con touch, módulo de 14 pines | Todos | Sí |
| 12 cables Dupont cortos | Todos | Sí |
| Red WiFi de 2.4 GHz | 17 al 20 | Sí para esos |
| Potenciómetro de 10 kΩ | 10 y 11 | Sí para esos |
| DHT22 o DHT11 | 12 | Sí para ese |
| Módulo de 4 relevadores | 13 | Opcional |
| microSD en FAT32 y pines soldados | 15 | Sí para ese |
| LED RGB de cátodo común y 3 resistencias de 220 Ω | 05 | Opcional |

## Conexiones

![Diagrama de conexiones entre la pantalla y el ESP32](docs/conexiones.svg)

| Pantalla | ESP32 | Para qué sirve |
|---|---|---|
| VCC | 5V (VIN) | Alimentación |
| GND | GND | Tierra |
| CS | GPIO 5 | Selección de la pantalla |
| RESET | GPIO 26 | Reinicio |
| D/C | GPIO 27 | Indica si llega un dato o un comando |
| SDI (MOSI) | GPIO 23 | Datos de imagen (compartido con T_DIN) |
| SCK | GPIO 18 | Reloj SPI (compartido con T_CLK) |
| LED | GPIO 25 | Luz de fondo, con brillo ajustable |
| SDO (MISO) | No conectar | Puede interferir con el touch |
| T_CLK | GPIO 18 | Reloj del touch |
| T_CS | GPIO 33 | Selección del touch |
| T_DIN | GPIO 23 | Datos hacia el touch |
| T_OUT | GPIO 19 | Datos desde el touch |
| T_IRQ | No conectar | No se necesita |

En otros módulos T_OUT aparece como T_DO: es el mismo pin.

### Componentes extra

| Programa | Conexión |
|---|---|
| 05 LED RGB | Rojo GPIO 4, verde GPIO 16, azul GPIO 17, con 220 Ω en cada color; común a GND |
| 08 Relevador | GPIO 4 |
| 10 y 11 Potenciómetro | Extremos a 3V3 y GND, centro a GPIO 34 |
| 12 DHT22 | VCC a 3V3, DATA a GPIO 21, GND a GND |
| 13 Relevadores | IN1 a IN4 en GPIO 4, 16, 17 y 22 |
| 15 microSD | SD_CS GPIO 22, SD_MOSI GPIO 13, SD_MISO GPIO 32, SD_SCK GPIO 14 |

> ⚠️ **Nunca más de 3.3 V en un GPIO.** Si conectas cargas de 127 V a los relevadores, desconecta la corriente antes de tocar los cables y pide ayuda a alguien con experiencia.

## Librerías

Se instalan desde **Herramientas > Administrar bibliotecas**. Para 20 de los 23 programas basta con LovyanGFX.

| Librería | Autor | Programas | Versión usada |
|---|---|---|---|
| LovyanGFX | lovyan03 | Todos | 1.3.2 |
| DHT sensor library | Adafruit | 12 | 1.4.7 |
| Adafruit Unified Sensor | Adafruit | 12 | 1.2.0 |
| ArduinoJson | Benoit Blanchon | 18 | 7.4.2 |
| PubSubClient | Nick O'Leary | 20 | 2.8 |

WiFi, WebServer, HTTPClient, SD, SPI y Preferences ya vienen con el núcleo **esp32** de Espressif.

## Instalación

1. Descarga el repositorio (**Code → Download ZIP**) y descomprímelo.
2. En Arduino IDE abre **Archivo > Preferencias** y agrega este gestor de tarjetas: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Instala el núcleo **esp32** de Espressif desde el Gestor de placas y la librería LovyanGFX.
4. Elige la placa **ESP32 Dev Module** y tu puerto.
5. Sube `01_Prueba_Pantalla`. Deben verse los colores correctos y cambiar las lecturas al tocar.
6. Sube `02_Touch_Dibujar` y toca las 4 esquinas. La calibración queda guardada para los demás.

En los programas 02 al 23, el botón **BOOT** repite la calibración. Púlsalo con el programa ya corriendo.

## Programas

Cada programa tiene su propio README con descripción, conexiones, instrucciones y retos.

### Primeros pasos

| # | Programa y nivel | Qué hace | Qué aprendes | Vista previa |
|---|---|---|---|---|
| 01 | [Prueba de pantalla](01_Prueba_Pantalla)<br>Principiante | Muestra colores y lecturas crudas del touch | Comprobar el cableado | <img src="docs/capturas/01_Prueba_Pantalla.png" alt="Prueba de pantalla" width="150"> |
| 02 | [Calibrar y dibujar](02_Touch_Dibujar)<br>Principiante | Calibra el touch y dibuja con 7 colores | Calibración y memoria permanente | <img src="docs/capturas/02_Touch_Dibujar.png" alt="Calibrar y dibujar" width="150"> |
| 03 | [Botones](03_Botones_Touch)<br>Principiante | Prende un LED y cambia el brillo | Botones y luz de fondo con PWM | <img src="docs/capturas/03_Botones_Touch.png" alt="Botones" width="150"> |

### Interfaz táctil

| # | Programa y nivel | Qué hace | Qué aprendes | Vista previa |
|---|---|---|---|---|
| 04 | [Menú con pantallas](04_Menu_Pantallas)<br>Intermedio | Cuatro pantallas y botón para volver | Navegar entre pantallas | <img src="docs/capturas/04_Menu_Pantallas.png" alt="Menú con pantallas" width="150"> |
| 05 | [Mezclador RGB](05_Mezclador_RGB)<br>Intermedio | Tres barras para formar un color | Barras deslizables y PWM | <img src="docs/capturas/05_Mezclador_RGB.png" alt="Mezclador RGB" width="150"> |
| 06 | [Calculadora](06_Calculadora)<br>Intermedio | Operaciones, porcentaje y signo | Matriz de botones y textos | <img src="docs/capturas/06_Calculadora.png" alt="Calculadora" width="150"> |
| 07 | [Cronómetro y temporizador](07_Cronometro_Temporizador)<br>Intermedio | Cuenta hacia arriba o hacia abajo | Medir tiempo con `millis()` | <img src="docs/capturas/07_Cronometro_Temporizador.png" alt="Cronómetro y temporizador" width="150"> |
| 08 | [Teclado con PIN](08_Teclado_PIN)<br>Intermedio | Activa una salida con el PIN correcto | Validar datos y bloquear por errores | <img src="docs/capturas/08_Teclado_PIN.png" alt="Teclado con PIN" width="150"> |
| 09 | [Teclado QWERTY](09_Teclado_QWERTY)<br>Intermedio | Escribe texto y lo manda al monitor serie | Captura de texto | <img src="docs/capturas/09_Teclado_QWERTY.png" alt="Teclado QWERTY" width="150"> |

### Sensores y control

| # | Programa y nivel | Qué hace | Qué aprendes | Vista previa |
|---|---|---|---|---|
| 10 | [Medidor de aguja](10_Medidor_Analogico)<br>Intermedio | Muestra una lectura analógica de 0 a 3.3 V | ADC, filtro y sprites | <img src="docs/capturas/10_Medidor_Analogico.png" alt="Medidor de aguja" width="150"> |
| 11 | [Gráfica en tiempo real](11_Grafica_Tiempo_Real)<br>Intermedio | Grafica la señal con pausa y velocidad | Arreglos y gráficas | <img src="docs/capturas/11_Grafica_Tiempo_Real.png" alt="Gráfica en tiempo real" width="150"> |
| 12 | [Temperatura y humedad](12_Termometro_DHT22)<br>Intermedio | Lee un DHT22 y guarda mínima y máxima | Lectura de sensores y errores | <img src="docs/capturas/12_Termometro_DHT22.png" alt="Temperatura y humedad" width="150"> |
| 13 | [Panel de relevadores](13_Panel_Relevadores)<br>Intermedio | Controla 4 salidas con interruptores | Salidas activas en bajo | <img src="docs/capturas/13_Panel_Relevadores.png" alt="Panel de relevadores" width="150"> |
| 14 | [Monitor del ESP32](14_Monitor_ESP32)<br>Principiante | Chip, memoria y tiempo encendido | Información del sistema | <img src="docs/capturas/14_Monitor_ESP32.png" alt="Monitor del ESP32" width="150"> |
| 15 | [Explorador de microSD](15_Explorador_microSD)<br>Avanzado | Abre imágenes y textos de la tarjeta | Archivos y un segundo bus SPI | <img src="docs/capturas/15_Explorador_microSD.png" alt="Explorador de microSD" width="150"> |

### WiFi e IoT

| # | Programa y nivel | Qué hace | Qué aprendes | Vista previa |
|---|---|---|---|---|
| 16 | [Buscador de redes](16_Escaner_WiFi)<br>Intermedio | Lista redes, canal y señal | Escaneo WiFi | <img src="docs/capturas/16_Escaner_WiFi.png" alt="Buscador de redes" width="150"> |
| 17 | [Reloj por internet](17_Reloj_NTP)<br>Avanzado | Hora y fecha exactas | NTP y zona horaria | <img src="docs/capturas/17_Reloj_NTP.png" alt="Reloj por internet" width="150"> |
| 18 | [Estación del clima](18_Estacion_Clima)<br>Avanzado | Clima actual de tu ciudad | API web y JSON | <img src="docs/capturas/18_Estacion_Clima.png" alt="Estación del clima" width="150"> |
| 19 | [Servidor web](19_Servidor_Web)<br>Avanzado | Manda mensajes y prende un LED desde el celular | Página web en el ESP32 | <img src="docs/capturas/19_Servidor_Web.png" alt="Servidor web" width="150"> |
| 20 | [Panel MQTT](20_Panel_MQTT)<br>Avanzado | Tres botones y mensajes recibidos | Publicar y suscribirse | <img src="docs/capturas/20_Panel_MQTT.png" alt="Panel MQTT" width="150"> |

### Juegos

| # | Programa y nivel | Qué hace | Qué aprendes | Vista previa |
|---|---|---|---|---|
| 21 | [Gato](21_Juego_Gato)<br>Avanzado | Juega contra el ESP32 | Algoritmo minimax | <img src="docs/capturas/21_Juego_Gato.png" alt="Gato" width="150"> |
| 22 | [Viborita](22_Juego_Viborita)<br>Avanzado | Flechas en pantalla y récord guardado | Lógica por pasos y `Preferences` | <img src="docs/capturas/22_Juego_Viborita.png" alt="Viborita" width="150"> |
| 23 | [Rompebloques](23_Juego_Rompebloques)<br>Avanzado | Barra deslizable, vidas y niveles | Movimiento y colisiones | <img src="docs/capturas/23_Juego_Rompebloques.png" alt="Rompebloques" width="150"> |

## Ajustes

Están al inicio de `Pantalla40.h`:

| Opción | Para qué sirve |
|---|---|
| `USAR_ILI9488` | `1` para ILI9488, `0` si tu módulo trae el chip ST7796 |
| `INVERTIR_COLORES` | `true` si los colores salen en negativo |
| `ORDEN_RGB` | `true` si el rojo y el azul salen cambiados |
| `ROTACION` | `1` o `3` horizontal, `0` o `2` vertical. Los programas 04 al 23 usan horizontal |
| `VELOCIDAD_SPI` | Baja a `20000000` si ves rayas o ruido |

## Si algo falla

| Lo que ves | Qué hacer |
|---|---|
| Pantalla blanca o imagen incorrecta | Revisa CS, D/C y RESET. Si están bien, pon `USAR_ILI9488` en `0` |
| El touch no responde | Revisa T_OUT, T_CS, T_CLK y T_DIN |
| El touch está corrido | Pulsa BOOT con el programa corriendo y calibra otra vez |
| Rayas o ruido | Usa cables más cortos y baja `VELOCIDAD_SPI` |
| No conecta a WiFi | Revisa nombre y clave. El ESP32 solo usa redes de 2.4 GHz |
| Se queda en "Connecting..." al subir | Mantén presionado BOOT hasta que empiece a subir |

## Tus contraseñas

- Los programas 17 al 20 traen `TU_RED_WIFI` y `TU_CLAVE`. Escribe tus datos solo en tu computadora y no los publiques.
- Cambia el PIN del programa 08. Es un ejemplo didáctico, no una cerradura de seguridad.
- El programa 19 no pide contraseña: úsalo solo en tu red local.
- El programa 20 usa un broker MQTT público, solo para practicar.

## Cursos, asesorías y proyectos a la medida

¿Necesitas un curso, asesoría para tu tesis o proyecto escolar, o un prototipo IoT para tu negocio?

San Juan del Río, Querétaro · [WhatsApp](https://wa.me/524271221183) · [YouTube](https://www.youtube.com/@AprendamosconScorpionSecurity) · [TikTok](https://www.tiktok.com/@scorpionmarcosanchez) · [Instagram](https://www.instagram.com/scorpion_marco_sanchez)
