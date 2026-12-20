/*****************************************************************************************
 * Project      : ESP32 + ILI9341 TFT Color Fill Test
 * File Name    : ILI9341_Color_Fill_Test.ino
 *
 * Description:
 * -----------------------------------------------------------------------------
 * This example demonstrates the basic operation of a 2.8-inch SPI TFT LCD
 * Display (ILI9341 Controller) with an ESP32-WROOM development board.
 *
 * The sketch continuously fills the entire display with different solid colors
 * to verify proper TFT initialization, SPI communication, and color rendering.
 * It is useful for checking display functionality and identifying issues such
 * as incorrect wiring, color inversion, or display defects.
 *
 * Features:
 * -----------------------------------------------------------------------------
 * ✔ Initializes the ILI9341 TFT Display
 * ✔ Displays full-screen solid colors
 * ✔ Cycles through multiple predefined colors
 * ✔ Useful for display verification and troubleshooting
 * ✔ Beginner-friendly example
 *
 * Hardware Used:
 * -----------------------------------------------------------------------------
 * • ESP32-WROOM Development Board
 * • 2.8" SPI TFT LCD Display (ILI9341)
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
 * Upload Speed   : 921600 (115200 also works)
 *
 * Display Output:
 * -----------------------------------------------------------------------------
 * The TFT cycles through the following colors every second:
 *
 *   1. Red
 *   2. Green
 *   3. Blue
 *   4. White
 *   5. Black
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

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  tft.begin();
  tft.setRotation(1);
}

void loop() {
  tft.fillScreen(ILI9341_RED);
  delay(1000);

  tft.fillScreen(ILI9341_GREEN);
  delay(1000);

  tft.fillScreen(ILI9341_BLUE);
  delay(1000);

  tft.fillScreen(ILI9341_WHITE);
  delay(1000);

  tft.fillScreen(ILI9341_BLACK);
  delay(1000);
}
