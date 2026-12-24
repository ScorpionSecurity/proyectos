/*
  Pantalla40.h - Configuracion de la pantalla TFT SPI de 4.0" (480x320) con touch XPT2046
  Placa: ESP32 normal (DevKit V1 / ESP32 Dev Module)
  Libreria: LovyanGFX (instalar desde el Gestor de Librerias)

  CONEXIONES
  Pantalla        ESP32
  VCC ........... 5V (VIN)
  GND ........... GND
  CS ............ GPIO 5
  RESET ......... GPIO 26
  D/C ........... GPIO 27
  SDI (MOSI) .... GPIO 23   (compartido con T_DIN)
  SCK ........... GPIO 18   (compartido con T_CLK)
  LED ........... GPIO 25
  SDO (MISO) .... NO CONECTAR (en muchos modulos interfiere con el touch)
  T_CLK ......... GPIO 18
  T_CS .......... GPIO 33
  T_DIN ......... GPIO 23
  T_OUT ......... GPIO 19
  T_IRQ ......... NO CONECTAR (no se necesita)
*/
#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <Preferences.h>

// ---------- OPCIONES QUE PUEDES CAMBIAR ----------
// 1 = ILI9488 (lo que dice el anuncio). 0 = ST7796 (otros modulos de 4.0" lo traen)
#define USAR_ILI9488      1
// Cambia a true si los colores salen en negativo (negro se ve blanco)
#define INVERTIR_COLORES  false
// Cambia a true si el rojo y el azul salen intercambiados
#define ORDEN_RGB         false
// 1 = horizontal, 3 = horizontal volteada, 0 y 2 = vertical
#define ROTACION          1
// Velocidad SPI. Si ves ruido, baja a 20000000. Con cables cortos prueba 40000000
#define VELOCIDAD_SPI     27000000
// -------------------------------------------------

#define PIN_SCK   18
#define PIN_MOSI  23
#define PIN_MISO  19
#define PIN_CS     5
#define PIN_DC    27
#define PIN_RST   26
#define PIN_LED   25
#define PIN_T_CS  33
#define PIN_BOOT   0   // Boton BOOT del ESP32: repite la calibracion

class Pantalla40 : public lgfx::LGFX_Device {
#if USAR_ILI9488
  lgfx::Panel_ILI9488 _panel;
#else
  lgfx::Panel_ST7796 _panel;
#endif
  lgfx::Bus_SPI _bus;
  lgfx::Light_PWM _luz;
  lgfx::Touch_XPT2046 _touch;

public:
  Pantalla40() {
    {  // Bus SPI
      auto c = _bus.config();
      c.spi_host = SPI3_HOST;
      c.spi_mode = 0;
      c.freq_write = VELOCIDAD_SPI;
      c.freq_read = 16000000;
      c.spi_3wire = false;
      c.use_lock = true;
      c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = PIN_SCK;
      c.pin_mosi = PIN_MOSI;
      c.pin_miso = PIN_MISO;
      c.pin_dc = PIN_DC;
      _bus.config(c);
      _panel.setBus(&_bus);
    }
    {  // Panel
      auto c = _panel.config();
      c.pin_cs = PIN_CS;
      c.pin_rst = PIN_RST;
      c.pin_busy = -1;
      c.panel_width = 320;
      c.panel_height = 480;
      c.readable = false;      // SDO de la pantalla no va conectado
      c.invert = INVERTIR_COLORES;
      c.rgb_order = ORDEN_RGB;
      c.bus_shared = true;     // El touch usa el mismo bus SPI
      _panel.config(c);
    }
    {  // Luz de fondo con brillo ajustable
      auto c = _luz.config();
      c.pin_bl = PIN_LED;
      c.invert = false;
      c.freq = 5000;
      c.pwm_channel = 7;
      _luz.config(c);
      _panel.setLight(&_luz);
    }
    {  // Touch XPT2046
      auto c = _touch.config();
      c.x_min = 300;
      c.x_max = 3900;
      c.y_min = 300;
      c.y_max = 3900;
      c.pin_int = -1;
      c.bus_shared = true;
      c.offset_rotation = 0;
      c.spi_host = SPI3_HOST;
      c.freq = 1000000;
      c.pin_sclk = PIN_SCK;
      c.pin_mosi = PIN_MOSI;
      c.pin_miso = PIN_MISO;
      c.pin_cs = PIN_T_CS;
      _touch.config(c);
      _panel.setTouch(&_touch);
    }
    setPanel(&_panel);
  }
};

inline void iniciarPantalla(Pantalla40 &tft) {
  pinMode(PIN_BOOT, INPUT_PULLUP);
  tft.init();
  tft.setRotation(ROTACION);
  tft.setBrightness(200);  // 0 a 255
  tft.fillScreen(TFT_BLACK);
}

// Calibra tocando las 4 esquinas y guarda el resultado en la memoria del ESP32
inline void calibrarTouch(Pantalla40 &tft) {
  uint16_t datos[8];
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(middle_center);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  tft.drawString("Calibracion del touch", tft.width() / 2, tft.height() / 2 - 20);
  tft.setFont(&fonts::FreeSans9pt7b);
  tft.drawString("Toca con la pluma cada esquina marcada", tft.width() / 2, tft.height() / 2 + 15);
  Serial.println("Calibrando: toca las 4 esquinas marcadas...");
  tft.calibrateTouch(datos, TFT_YELLOW, TFT_BLACK, 20);

  Preferences memoria;
  memoria.begin("touch40", false);
  memoria.putBytes("cal", datos, sizeof(datos));
  memoria.end();
  tft.fillScreen(TFT_BLACK);
  Serial.println("Calibracion guardada.");
}

// Usa la calibracion guardada; si no existe, la pide (solo la primera vez)
inline void prepararTouch(Pantalla40 &tft) {
  uint16_t datos[8];
  Preferences memoria;
  memoria.begin("touch40", false);
  bool hay = memoria.getBytesLength("cal") == sizeof(datos);
  if (hay) memoria.getBytes("cal", datos, sizeof(datos));
  memoria.end();
  if (hay) tft.setTouchCalibrate(datos);
  else calibrarTouch(tft);
}
