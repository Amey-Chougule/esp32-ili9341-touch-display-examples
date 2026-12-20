# ESP32 + 2.8" ILI9341 TFT Touch Display Examples

![Platform](https://img.shields.io/badge/platform-ESP32-blue)
![Framework](https://img.shields.io/badge/framework-Arduino-00979D)
![Display](https://img.shields.io/badge/display-ILI9341%20320x240-orange)
![Touch](https://img.shields.io/badge/touch-XPT2046-lightgrey)

A set of Arduino examples for the popular **2.8" SPI TFT LCD (ILI9341, 320×240)** with an **XPT2046 resistive touch controller**, running on an **ESP32-WROOM** board. The examples start with a basic screen test and build up to a touch GUI and an animated, serial-controlled gauge. They're a practical starting point for embedded HMI and dashboard projects.

---

## Examples

| # | Sketch | What it shows | Touch |
|:-:|---|---|:-:|
| 1 | [`ILI9341_Color_Fill_Test`](ILI9341_Color_Fill_Test/ILI9341_Color_Fill_Test.ino) | Full-screen red → green → blue → white → black cycle. Quick check of wiring, SPI and colour rendering. | — |
| 2 | [`ILI9341_Basic_Text_Display`](ILI9341_Basic_Text_Display/ILI9341_Basic_Text_Display.ino) | Static text in several sizes, with the touch controller safely disabled on the shared SPI bus. | — |
| 3 | [`ILI9341_Touch_Color_Test`](ILI9341_Touch_Color_Test/ILI9341_Touch_Color_Test.ino) | Each tap cycles through 10 background colours and shows the colour name; raw touch X/Y is printed to Serial. | ✔ |
| 4 | [`ILI9341_Touch_Buttons`](ILI9341_Touch_Buttons/ILI9341_Touch_Buttons.ino) | Four on-screen toggle buttons (green = ON, red = OFF) with calibrated touch mapping and debouncing; events go to Serial. | ✔ |
| 5 | [`ILI9341_Circular_Gauge`](ILI9341_Circular_Gauge/ILI9341_Circular_Gauge.ino) | 270° gauge with green/yellow/red zones, major/minor ticks, labels and an animated needle. Send a value 0–100 over Serial to move it. | — |

The order above is the suggested learning path.

---

## Hardware

| Component | Notes |
|---|---|
| ESP32-WROOM development board | e.g. ESP32 DevKit V1 / DevKitC |
| 2.8" SPI TFT LCD, ILI9341 controller | 320×240, 3.3 V logic |
| XPT2046 resistive touch controller | Built into most 2.8" ILI9341 modules |
| Jumper wires / breadboard | |

### Wiring

The display and the touch controller **share one SPI bus** (VSPI). Each has its own chip-select pin.

| Display pin | ESP32 GPIO | | Touch pin | ESP32 GPIO |
|---|:-:|---|---|:-:|
| VCC | 3.3 V | | T_CLK | 18 (shared SCK) |
| GND | GND | | T_DIN | 23 (shared MOSI) |
| CS | 5 | | T_DO | 19 (shared MISO) |
| RESET | 4 | | T_CS | 21 |
| DC / RS | 2 | | T_IRQ | 22 |
| SDI (MOSI) | 23 | | | |
| SCK | 18 | | | |
| SDO (MISO) | 19 | | | |
| LED (backlight) | 3.3 V | | | |

```
           ESP32-WROOM                     2.8" ILI9341 + XPT2046
        ┌───────────────┐                 ┌──────────────────────┐
        │          3V3  ├─────────────────┤ VCC, LED             │
        │          GND  ├─────────────────┤ GND                  │
        │       GPIO 5  ├─────────────────┤ CS                   │
        │       GPIO 4  ├─────────────────┤ RESET                │
        │       GPIO 2  ├─────────────────┤ DC                   │
        │      GPIO 23  ├────────┬────────┤ SDI (MOSI)           │
        │               │        └────────┤ T_DIN                │
        │      GPIO 19  ├────────┬────────┤ SDO (MISO)           │
        │               │        └────────┤ T_DO                 │
        │      GPIO 18  ├────────┬────────┤ SCK                  │
        │               │        └────────┤ T_CLK                │
        │      GPIO 21  ├─────────────────┤ T_CS                 │
        │      GPIO 22  ├─────────────────┤ T_IRQ                │
        └───────────────┘                 └──────────────────────┘
```

---

## Software setup

1. Install **Arduino IDE 2.x**.
2. Add the **ESP32 board package** by Espressif via *Boards Manager*.
3. Install these libraries from *Library Manager*:
   - **Adafruit GFX Library**
   - **Adafruit ILI9341**
   - **XPT2046_Touchscreen** by Paul Stoffregen (touch examples only)
4. Board settings:

   | Setting | Value |
   |---|---|
   | Board | ESP32 Dev Module |
   | Flash Mode | QIO |
   | Flash Frequency | 80 MHz |
   | Upload Speed | 921600 (115200 if uploads fail) |

5. Open a sketch folder, upload, and open the Serial Monitor at **115200 baud**.

---

## Using the examples

### Circular gauge

Open the Serial Monitor (115200 baud) and type a number from **0 to 100**, then press Enter. The needle sweeps smoothly to the new value. The centre read-out changes colour by zone:

| Range | Zone |
|---|---|
| 0–59 | Green |
| 60–79 | Yellow |
| 80–100 | Red |

The gauge runs in portrait orientation (`setRotation(0)`). Centre, radius and needle length can be changed with `CENTER_X`, `CENTER_Y`, `RADIUS` and `NEEDLE_LENGTH`.

### Touch buttons

Each tap toggles a button and prints, for example, `Button 2 ON`. Button positions and labels are set in the `btn[]` array, so adding more buttons is just more entries.

---

## Touch calibration

Resistive panels differ from module to module. The touch sketches convert raw XPT2046 readings to screen pixels with:

```cpp
#define TS_MINX 250
#define TS_MAXX 3850
#define TS_MINY 250
#define TS_MAXY 3850

int x = map(p.x, TS_MINX, TS_MAXX, 320, 0);
int y = map(p.y, TS_MINY, TS_MAXY, 240, 0);
```

To calibrate your own panel:

1. Flash `ILI9341_Touch_Color_Test` and tap the four corners while watching the raw X/Y values in the Serial Monitor.
2. Put the minimum and maximum readings into `TS_MINX/MAXX/MINY/MAXY`.
3. If taps land mirrored, swap the output range (`0, 320` ↔ `320, 0`). If X and Y are swapped, change the `ts.setRotation()` value.

---

## Troubleshooting

| Symptom | Fix |
|---|---|
| **White screen** after upload | The touch controller is fighting the display on the shared SPI bus. Drive `T_CS` (GPIO 21) **HIGH** before `tft.begin()`, as `ILI9341_Basic_Text_Display` does. Also add this to `ILI9341_Color_Fill_Test` if you see the problem there. |
| Colours inverted or wrong | Check the module's controller really is an ILI9341. Some modules ship with ST7789 or ILI9342. Try `tft.invertDisplay(true)`. |
| Touch doesn't respond | Check T_CS = 21 and T_IRQ = 22, and that `XPT2046_Touchscreen` is installed. |
| Taps register in the wrong place | Recalibrate; see [Touch calibration](#touch-calibration). |
| Upload fails at 921600 | Lower Upload Speed to 115200, or hold **BOOT** while uploading. |
| Dim or flickering screen | Power the LED pin from 3.3 V and use a good USB cable or supply. |

---

## Repository structure

```
.
├── ILI9341_Color_Fill_Test/
│   └── ILI9341_Color_Fill_Test.ino
├── ILI9341_Basic_Text_Display/
│   └── ILI9341_Basic_Text_Display.ino
├── ILI9341_Touch_Color_Test/
│   └── ILI9341_Touch_Color_Test.ino
├── ILI9341_Touch_Buttons/
│   └── ILI9341_Touch_Buttons.ino
├── ILI9341_Circular_Gauge/
│   └── ILI9341_Circular_Gauge.ino
├── .gitignore
└── README.md
```

Each sketch is in a folder of the same name, as the Arduino IDE expects.

---

## Roadmap

- [ ] Touch-driven gauge (drag to set value)
- [ ] Flicker-free rendering with `GFXcanvas16` off-screen buffers
- [ ] Multi-page menu UI with navigation buttons
- [ ] Live sensor dashboard (temperature / humidity / voltage)
- [ ] Port to TFT_eSPI for faster DMA-based drawing
- [ ] LVGL example

---

## Author

**Amey Chougule**

© 2026 Amey Chougule. All rights reserved. You're welcome to read and learn from these examples. Please contact the author before redistributing or reusing them commercially.
