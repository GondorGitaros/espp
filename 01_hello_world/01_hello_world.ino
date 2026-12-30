/*
 * 01 - Hello World (a legegyszerűbb kezdő program)
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * Rajzol egy fekete hátteret, egy piros kört és kiírja, hogy "Szia!".
 */

#include <LovyanGFX.hpp>

// =============================================================================
// KIJELZŐ BEÁLLÍTÁS (ESP32-C3 SuperMini) — ezt elég mindig csak bemásolni
// =============================================================================
class Display : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 panel;
  lgfx::Bus_SPI      bus;
  lgfx::Light_PWM    bl;

public:
  Display() {
    auto b = bus.config();
    b.spi_host   = SPI2_HOST;
    b.spi_mode   = 0;
    b.freq_write = 40000000;
    b.pin_sclk   = 6;   // SCL / SCK
    b.pin_mosi   = 7;   // SDA / MOSI
    b.pin_miso   = -1;
    b.pin_dc     = 3;   // DC
    bus.config(b);
    panel.setBus(&bus);

    auto p = panel.config();
    p.pin_cs       = 10;   // CS
    p.pin_rst      = 1;    // RES / RST
    p.panel_width  = 170;
    p.panel_height = 320;
    p.offset_x     = 35;   // 170px-es panel középre igazítása a 240px-es ST7789-ben
    p.invert       = true; // jó színekhez
    panel.config(p);

    auto l = bl.config();
    l.pin_bl      = 0;     // BLK
    l.pwm_channel = 0;     // C3-on 0..5 használható
    bl.config(l);
    panel.setLight(&bl);

    setPanel(&panel);
  }
};

Display tft;

// =============================================================================
// INNENTŐL A TE KÓDOD
// =============================================================================
void setup() {
  tft.init();
  tft.setRotation(1);      // fekvő 320x170 (ha fejjel lefelé van: írd 3-ra)
  tft.setBrightness(200);  // fényerő 0..255

  tft.fillScreen(TFT_BLACK);              // fekete háttér
  tft.fillCircle(160, 85, 50, TFT_RED);   // piros kör középen (x=160, y=85, r=50)

  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(3);
  tft.drawString("Szia!", 116, 74);       // fehér szöveg a kör közepén
}

void loop() {
  // statikus képnél ez maradhat üresen
}
