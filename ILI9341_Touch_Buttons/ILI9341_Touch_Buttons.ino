/*****************************************************************************************
 * Project      : ESP32 + ILI9341 TFT Touch Button Interface
 * File Name    : ILI9341_Touch_Buttons.ino
 *
 * Description:
 * -----------------------------------------------------------------------------
 * This example demonstrates a basic Touch Graphical User Interface (GUI) using
 * a 2.8-inch SPI TFT LCD Display (ILI9341) with an onboard XPT2046 Resistive
 * Touch Controller and an ESP32-WROOM development board.
 *
 * The project creates four touch buttons on the TFT display. Each button acts
 * as a toggle switch, changing its state between ON and OFF when touched.
 * The current state is indicated by the button color and printed to the
 * Serial Monitor.
 *
 * Features:
 * -----------------------------------------------------------------------------
 * ✔ Initializes the ILI9341 TFT Display
 * ✔ Initializes the XPT2046 Touch Controller
 * ✔ Four interactive touch buttons
 * ✔ Toggle ON/OFF functionality
 * ✔ Green Button  = ON
 * ✔ Red Button    = OFF
 * ✔ Serial Monitor output for button events
 * ✔ Simple touch-based GUI example
 *
 * Hardware Used:
 * -----------------------------------------------------------------------------
 * • ESP32-WROOM Development Board
 * • 2.8" SPI TFT LCD Display (ILI9341)
 * • Resistive Touch Controller (XPT2046)
 *
 * TFT Pin Connections:
 * -----------------------------------------------------------------------------
 * TFT VCC   -> ESP32 3.3V
 * TFT GND   -> ESP32 GND
 * TFT CS    -> GPIO 5
 * TFT RST   -> GPIO 4
 * TFT DC    -> GPIO 2
 * TFT MOSI  -> GPIO 23
 * TFT MISO  -> GPIO 19
 * TFT SCK   -> GPIO 18
 * TFT LED   -> 3.3V
 *
 * Touch Pin Connections:
 * -----------------------------------------------------------------------------
 * TOUCH CS   -> GPIO 21
 * TOUCH IRQ  -> GPIO 22
 * TOUCH CLK  -> GPIO 18 (Shared SPI)
 * TOUCH DIN  -> GPIO 23 (Shared SPI)
 * TOUCH DO   -> GPIO 19 (Shared SPI)
 *
 * Touch Calibration:
 * -----------------------------------------------------------------------------
 * This display requires touch calibration. Depending on the display module,
 * the X and/or Y axes may need to be inverted or swapped.
 *
 * Example:
 *     x = 320 - x;
 *     y = 240 - y;
 *
 * Adjust TS_MINX, TS_MAXX, TS_MINY and TS_MAXY according to your display.
 *
 * Required Libraries:
 * -----------------------------------------------------------------------------
 * • Adafruit GFX Library
 * • Adafruit ILI9341 Library
 * • XPT2046_Touchscreen Library
 * • SPI (Built-in)
 *
 * Arduino IDE Settings:
 * -----------------------------------------------------------------------------
 * Board          : ESP32 Dev Module
 * Flash Mode     : QIO
 * Flash Frequency: 80 MHz
 * Upload Speed   : 921600 (115200 also supported)
 *
 * Serial Output:
 * -----------------------------------------------------------------------------
 * Button 1 ON
 * Button 1 OFF
 * Button 2 ON
 * Button 3 OFF
 * ...
 *
 * Created By : Amey Chougule
 * Date       : 04 August 2026
 * Version    : 1.0
 *
 * Copyright (c) 2026 Amey Chougule
 * All Rights Reserved.
 *****************************************************************************************/
 
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

// ---------------- TFT ----------------
#define TFT_CS     5
#define TFT_DC     2
#define TFT_RST    4

// ---------------- Touch ----------------
#define TOUCH_CS   21
#define TOUCH_IRQ  22

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

// Touch calibration values
// You may need to adjust these for your display
#define TS_MINX 250
#define TS_MAXX 3850
#define TS_MINY 250
#define TS_MAXY 3850

bool buttonState[4] = {false, false, false, false};

// Button structure
struct Button {
  int x;
  int y;
  int w;
  int h;
  String label;
};

Button btn[4] = {
  {20, 40, 120, 60, "Button 1"},
  {180,40,120,60, "Button 2"},
  {20,130,120,60, "Button 3"},
  {180,130,120,60, "Button 4"}
};

void drawButton(int i)
{
  uint16_t color = buttonState[i] ? ILI9341_GREEN : ILI9341_RED;

  tft.fillRoundRect(btn[i].x, btn[i].y, btn[i].w, btn[i].h, 8, color);
  tft.drawRoundRect(btn[i].x, btn[i].y, btn[i].w, btn[i].h, 8, ILI9341_WHITE);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);

  int16_t x1, y1;
  uint16_t w, h;

  tft.getTextBounds(btn[i].label, 0, 0, &x1, &y1, &w, &h);

  tft.setCursor(
    btn[i].x + (btn[i].w - w)/2,
    btn[i].y + (btn[i].h - h)/2
  );

  tft.print(btn[i].label);
}

void drawUI()
{
  tft.fillScreen(ILI9341_BLACK);

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_CYAN);
  tft.setCursor(45,10);
  tft.println("ESP32 Touch Buttons");

  for(int i=0;i<4;i++)
    drawButton(i);
}

void setup()
{
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(1);

  ts.begin();
  ts.setRotation(1);

  drawUI();
}

void loop()
{
  if(ts.touched())
  {
    TS_Point p = ts.getPoint();

   int x = map(p.x, TS_MINX, TS_MAXX, 320, 0);
int y = map(p.y, TS_MINY, TS_MAXY, 240, 0);

    for(int i=0;i<4;i++)
    {
      if(x > btn[i].x &&
         x < btn[i].x + btn[i].w &&
         y > btn[i].y &&
         y < btn[i].y + btn[i].h)
      {
        buttonState[i] = !buttonState[i];

        drawButton(i);

        Serial.print("Button ");
        Serial.print(i + 1);

        if(buttonState[i])
          Serial.println(" ON");
        else
          Serial.println(" OFF");

        while(ts.touched());
        delay(200);
      }
    }
  }
}
