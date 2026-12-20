/*****************************************************************************************
 * Project      : ESP32 + ILI9341 TFT Basic Text Display
 * File Name    : ILI9341_Basic_Text_Display.ino
 *
 * Description:
 * -----------------------------------------------------------------------------
 * This example demonstrates the basic interfacing of a 2.8-inch SPI TFT LCD
 * Display (ILI9341 Controller) with an ESP32-WROOM development board.
 *
 * The sketch initializes the TFT display and prints static text in different
 * sizes and colors. This example is intended as a beginner-friendly introduction
 * to displaying text on the ILI9341 TFT.
 *
 * NOTE:
 * -----------------------------------------------------------------------------
 * This TFT module includes an onboard XPT2046 Resistive Touch Controller.
 * Although touch functionality is NOT used in this example, the touch
 * controller shares the same SPI bus (MOSI, MISO and SCK) as the TFT.
 *
 * Therefore, the Touch Chip Select (T_CS) pin must be configured as an OUTPUT
 * and driven HIGH before initializing the TFT display. This disables the touch
 * controller and prevents SPI bus conflicts that can result in a white screen.
 *
 * Features:
 * -----------------------------------------------------------------------------
 * ✔ Initializes the ILI9341 TFT Display
 * ✔ Disables the XPT2046 Touch Controller
 * ✔ Displays static text in multiple sizes
 * ✔ Demonstrates different text colors
 * ✔ Beginner-friendly example
 *
 * Hardware Used:
 * -----------------------------------------------------------------------------
 * • ESP32-WROOM Development Board
 * • 2.8" SPI TFT LCD Display (ILI9341)
 * • Onboard Resistive Touch Controller (XPT2046)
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
 * Touch Controller (Disabled):
 * -----------------------------------------------------------------------------
 * TOUCH CS  -> GPIO 21 (Configured HIGH)
 * TOUCH IRQ -> GPIO 22 (Unused)
 * TOUCH CLK -> GPIO 18 (Shared SPI Clock)
 * TOUCH DIN -> GPIO 23 (Shared SPI MOSI)
 * TOUCH DO  -> GPIO 19 (Shared SPI MISO)
 *
 * Required Libraries:
 * -----------------------------------------------------------------------------
 * • Adafruit GFX Library
 * • Adafruit ILI9341 Library
 * • SPI (Built-in)
 *
 * Arduino IDE Settings:
 * -----------------------------------------------------------------------------
 * Board          : ESP32 Dev Module
 * Flash Mode     : QIO
 * Flash Frequency: 80 MHz
 * Upload Speed   : 921600 (115200 also supported)
 *
 * Output:
 * -----------------------------------------------------------------------------
 * • White background
 * • Black text
 * • Basic project information
 * • Demonstrates text rendering on the TFT display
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

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

// Touch CS must be kept HIGH because TFT and Touch share SPI
#define TOUCH_CS 21

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup()
{
  Serial.begin(115200);

  // Disable touch controller
  pinMode(TOUCH_CS, OUTPUT);
  digitalWrite(TOUCH_CS, HIGH);

  tft.begin();
  tft.setRotation(1);

  tft.fillScreen(ILI9341_WHITE);

  tft.setTextColor(ILI9341_BLACK);
  tft.setTextSize(3);
  tft.setCursor(20, 30);
  tft.println("ESP32 TFT");

  tft.setTextSize(2);
  tft.setCursor(20, 80);
  tft.println("ILI9341 Display");

  tft.setCursor(20, 120);
  tft.println("Basic Text Demo");

  tft.setCursor(20, 170);
  tft.println("By Amey Chougule");
}

void loop()
{
}
