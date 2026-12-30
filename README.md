# espp — ESP32-C3 SuperMini + 1.9" ST7789 (320×170) példakódok

Egyszerű, lépésről lépésre felépített, működő Arduino példaprogramok **ESP32-C3 SuperMini** és **1.9" ST7789 SPI (170×320)** kijelzőhöz a **LovyanGFX** könyvtárral.

Minden mappa önállóan megnyitható Arduino IDE-ben (csak nyisd meg benne a `.ino` fájlt és töltsd fel).

---

## Bekötés (ESP32-C3 SuperMini ↔ 1.9" ST7789)

| ESP32-C3 SuperMini | 1.9" ST7789 kijelző | Megjegyzés |
| :--- | :--- | :--- |
| `GND` | `GND` | Föld |
| `3V3` | `VCC` | **Csak 3.3V!** |
| `GPIO 6` | `SCL` / `SCK` | SPI órajel |
| `GPIO 7` | `SDA` / `MOSI` | SPI adat |
| `GPIO 10` | `CS` | Chip Select |
| `GPIO 3` | `DC` | Data / Command |
| `GPIO 1` | `RES` / `RST` | Reset |
| `GPIO 0` | `BLK` / `BL` | Háttérvilágítás (PWM fényerő) |

---

## Arduino IDE beállítások

1. **Könyvtár telepítése:** Library Manager → keress rá: **`LovyanGFX`** (by lovyan03) → Install.
2. **Board kiválasztása:** `Nologo ESP32C3 Super Mini` *(vagy `ESP32C3 Dev Module`)*.
3. **Ajánlott opciók (Tools menü):**
   - **Flash Mode:** `DIO`
   - **USB CDC On Boot:** `Enabled`

---

## Példakódok (a legegyszerűbbtől a látványosabbakig)

| # | Mappa | Mit csinál? | Mit tanulsz belőle? |
| :--- | :--- | :--- | :--- |
| 01 | [`01_hello_world`](01_hello_world/01_hello_world.ino) | Fekete háttér, piros kör, „Szia!” szöveg | Kijelző indítás, alap rajzolás és szöveg |
| 02 | [`02_alakzatok_szinek`](02_alakzatok_szinek/02_alakzatok_szinek.ino) | Alakzatok, keretek, egyedi RGB színek | `fillRect`, `drawRoundRect`, `fillTriangle`, `color565` |
| 03 | [`03_szamlalo_stopper`](03_szamlalo_stopper/03_szamlalo_stopper.ino) | Élő stopperóra másodperc számlálóval | `millis()`, szöveg frissítése villogás nélkül |
| 04 | [`04_pattogo_labda`](04_pattogo_labda/04_pattogo_labda.ino) | Sima 60 FPS pattogó, színváltó labda | `LGFX_Sprite` (`canvas`) — villogásmentes animáció |
| 05 | [`05_csillagos_eg`](05_csillagos_eg/05_csillagos_eg.ino) | 3D „űrutazás” csillagmező animáció | Tömbök, 3D vetítés, `canvas.pushSprite(0, 0)` |
| 06 | [`06_szivarvany_hullam`](06_szivarvany_hullam/06_szivarvany_hullam.ino) | Hullámzó szivárvány sávok + pulzáló fényerő | `sinf()`, színátmenetek, `setBrightness()` |
| 07 | [`07_analog_ora`](07_analog_ora/07_analog_ora.ino) | Analóg + digitális óra indulástól mérve | Körkoordináták (`cosf`/`sinf`), mutatók rajzolása |

---

## Gyors puska a rajzoló parancsokhoz

Fekvő módban (`tft.setRotation(1)`) a kijelző **320 px széles (`x`: 0..319)** és **170 px magas (`y`: 0..169)**. A `(0, 0)` a bal felső sarok.

```cpp
tft.fillScreen(TFT_BLACK);                 // teljes háttér kitöltése
tft.drawPixel(x, y, TFT_WHITE);            // egyetlen pixel
tft.drawLine(x1, y1, x2, y2, TFT_YELLOW);  // vonal
tft.drawRect(x, y, w, h, TFT_CYAN);        // üres téglalap
tft.fillRect(x, y, w, h, TFT_GREEN);       // teli téglalap
tft.fillRoundRect(x, y, w, h, r, TFT_RED); // lekerekített téglalap
tft.drawCircle(x, y, r, TFT_MAGENTA);      // üres kör
tft.fillCircle(x, y, r, TFT_RED);          // teli kör
tft.fillTriangle(x1,y1, x2,y2, x3,y3, sz); // teli háromszög
tft.setTextColor(TFT_WHITE);               // szövegszín
tft.setTextSize(2);                        // betűméret (1, 2, 3...)
tft.drawString("Szia!", x, y);             // szöveg kiírása
uint16_t szin = tft.color565(255, 128, 0); // saját RGB szín (0..255)
```

*(Ha animálsz, ugyanezeket a parancsokat a `canvas`-on hívd meg, majd a `loop()` végén: `canvas.pushSprite(0, 0);`.)*
