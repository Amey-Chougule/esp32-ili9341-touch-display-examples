/*****************************************************************************************
 * Project      : ESP32 + 2.8" ILI9341 TFT Touch Display Test
 * File Name    : ILI9341_Touch_Color_Test.ino
 *
 * Description  :
 * -----------------------------------------------------------------------------
 * This example demonstrates the interfacing of a 2.8-inch SPI TFT LCD Display
 * (ILI9341 Controller) with a Resistive Touch Panel (XPT2046) using an ESP32-WROOM.
 *
 * Features:
 *   ✔ Initializes the ILI9341 TFT Display
 *   ✔ Initializes the XPT2046 Resistive Touch Controller
 *   ✔ Changes the screen background color on every touch
 *   ✔ Displays current color information on the TFT
 *   ✔ Prints touch coordinates to the Serial Monitor
 *
 * Hardware Used:
 * -----------------------------------------------------------------------------
 * • ESP32-WROOM Development Board
 * • 2.8" SPI TFT LCD (ILI9341)
 * • Resistive Touch Controller (XPT2046)
 *
 * TFT Pin Connections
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
 * Touch Pin Connections
 * -----------------------------------------------------------------------------
 * T_CLK     -> GPIO 18
 * T_CS      -> GPIO 21
 * T_DIN     -> GPIO 23
 * T_DO      -> GPIO 19
 * T_IRQ     -> GPIO 22
 *
 * Note:
 * -----------------------------------------------------------------------------
 * TFT Display and Touch Controller share the same SPI Bus.
 *
 * Required Libraries:
 * -----------------------------------------------------------------------------
 * • Adafruit GFX Library
 * • Adafruit ILI9341 Library
 * • XPT2046_Touchscreen Library
 * • SPI (Built-in)
 *
 * Arduino IDE:
 * -----------------------------------------------------------------------------
 * Board        : ESP32 Dev Module
 * Flash Mode   : QIO
 * Upload Speed : 921600 (or 115200)
 *
 * Created By   : Amey Chougule
 * Date         : 04 August 2026
 * Version      : 1.0
 *
 * Copyright (c) 2026 Amey Chougule
 * All Rights Reserved.
 *****************************************************************************************/
 
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

// TFT Pins
#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

// Touch Pins
#define TOUCH_CS 21
#define TOUCH_IRQ 22

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

// Colors
uint16_t colors[] = {
  ILI9341_RED,
  ILI9341_GREEN,
  ILI9341_BLUE,
  ILI9341_YELLOW,
  ILI9341_CYAN,
  ILI9341_MAGENTA,
  ILI9341_WHITE,
  ILI9341_ORANGE,
  ILI9341_PINK,
  ILI9341_BLACK
};

const char *names[] = {
  "RED","GREEN","BLUE","YELLOW","CYAN",
  "MAGENTA","WHITE","ORANGE","PINK","BLACK"
};

int colorIndex = 0;

void drawScreen()
{
  tft.fillScreen(colors[colorIndex]);

  uint16_t txtColor =
      (colors[colorIndex] == ILI9341_BLACK) ? ILI9341_WHITE : ILI9341_BLACK;

  tft.setTextColor(txtColor);
  tft.setTextSize(3);

  tft.setCursor(20,30);
  tft.println("ESP32 TFT");

  tft.setTextSize(2);
  tft.setCursor(20,80);
  tft.print("Color:");

  tft.setCursor(20,110);
  tft.println(names[colorIndex]);

  tft.setCursor(20,170);
  tft.println("Touch Screen");
}

void setup()
{
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(1);

  ts.begin();
  ts.setRotation(1);

  drawScreen();

  Serial.println("Touch the screen...");
}

void loop()
{
  if (ts.touched())
  {
    TS_Point p = ts.getPoint();

    Serial.print("X = ");
    Serial.print(p.x);

    Serial.print("   Y = ");
    Serial.println(p.y);

    colorIndex++;
    if(colorIndex >= 10)
      colorIndex = 0;

    drawScreen();

    while(ts.touched())
      delay(10);

    delay(150);
  }
}
