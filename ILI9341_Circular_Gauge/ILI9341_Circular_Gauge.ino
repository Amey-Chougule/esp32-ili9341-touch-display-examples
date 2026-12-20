/*****************************************************************************************
 * Project      : ESP32 Circular Gauge (Part 1)
 * File Name    : ILI9341_Circular_Gauge.ino
 *
 * Description:
 * -----------------------------------------------------------------------------
 * Draws a complete circular gauge on a 2.8" ILI9341 TFT Display.
 *
 * Features
 * -----------------------------------------------------------------------------
 * ✔ Circular Gauge
 * ✔ Green-Yellow-Red Scale
 * ✔ Major & Minor Tick Marks
 * ✔ Number Labels
 * ✔ Center Hub
 * ✔ Portrait Mode
 *
 * Created By : Amey Chougule
 * Date       : 04-Aug-2026
 *****************************************************************************************/

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS     5
#define TFT_DC     2
#define TFT_RST    4

// Disable Touch Controller
#define TOUCH_CS   21

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

#define CENTER_X   120
#define CENTER_Y   170
#define RADIUS     90

// ---------------- Gauge Variables ----------------

int currentValue = 0;
int previousValue = 0;

#define NEEDLE_LENGTH 65

//--------------------------------------------------

void drawGauge()
{
  tft.fillScreen(ILI9341_BLACK);

  // Value Box
tft.fillRoundRect(40, 275, 160, 40, 8, ILI9341_DARKGREY);
tft.drawRoundRect(40, 275, 160, 40, 8, ILI9341_WHITE);

  // Title
  tft.setTextColor(ILI9341_CYAN);
  tft.setTextSize(2);
  tft.setCursor(40,20);
  tft.println("Circular Gauge");

  // Outer Circle
  tft.drawCircle(CENTER_X,CENTER_Y,RADIUS,ILI9341_WHITE);
  tft.drawCircle(CENTER_X,CENTER_Y,RADIUS-1,ILI9341_WHITE);

  //---------------------------------------------
  // Tick Marks
  //---------------------------------------------

  for(int i=0;i<=100;i++)
  {
    float angle = map(i,0,100,-135,135);

    float rad = angle * 0.0174532925;

    int r1,r2;

    if(i%10==0)
    {
      r1 = RADIUS-18;
      r2 = RADIUS-2;
    }
    else
    {
      r1 = RADIUS-10;
      r2 = RADIUS-2;
    }

    int x1 = CENTER_X + cos(rad)*r1;
    int y1 = CENTER_Y + sin(rad)*r1;

    int x2 = CENTER_X + cos(rad)*r2;
    int y2 = CENTER_Y + sin(rad)*r2;

    uint16_t color;

    if(i<60)
      color = ILI9341_GREEN;
    else if(i<80)
      color = ILI9341_YELLOW;
    else
      color = ILI9341_RED;

    tft.drawLine(x1,y1,x2,y2,color);
  }

  //---------------------------------------------
  // Numbers
  //---------------------------------------------

  tft.setTextSize(1);

  for(int i=0;i<=100;i+=10)
  {
    float angle = map(i,0,100,-135,135);

    float rad = angle * 0.0174532925;

    int x = CENTER_X + cos(rad)*(RADIUS-35);
    int y = CENTER_Y + sin(rad)*(RADIUS-35);

    tft.setTextColor(ILI9341_WHITE);

    String txt = String(i);

    int16_t x1,y1;
    uint16_t w,h;

    tft.getTextBounds(txt,0,0,&x1,&y1,&w,&h);

    tft.setCursor(x-w/2,y-h/2);

    tft.print(txt);
  }

  //---------------------------------------------
  // Needle Hub
  //---------------------------------------------

  tft.fillCircle(CENTER_X,CENTER_Y,8,ILI9341_WHITE);
  tft.fillCircle(CENTER_X,CENTER_Y,4,ILI9341_RED);

}

//-------------------------------------------------------

// --------------------------------------------------
// Draw Needle
// --------------------------------------------------
void drawNeedle(int value, uint16_t color)
{
  value = constrain(value, 0, 100);

  float angle = -135.0 + (270.0 * value / 100.0);

  float rad = radians(angle);

  int x = CENTER_X + cos(rad) * NEEDLE_LENGTH;
  int y = CENTER_Y + sin(rad) * NEEDLE_LENGTH;

  tft.drawLine(CENTER_X, CENTER_Y, x, y, color);

  tft.fillCircle(CENTER_X, CENTER_Y, 6, ILI9341_WHITE);
  tft.fillCircle(CENTER_X, CENTER_Y, 3, ILI9341_RED);
}

// --------------------------------------------------
// Update Value
// --------------------------------------------------
void updateValue(int value)
{
  value = constrain(value, 0, 100);

  // Erase old needle
  drawNeedle(previousValue, ILI9341_BLACK);

  // Draw new needle
  drawNeedle(value, ILI9341_CYAN);

  //draw guage function call
  drawValue(value);

  previousValue = value;
}

void drawValue(int value)
{
  // Clear only inside of the box
  tft.fillRect(45, 280, 150, 30, ILI9341_DARKGREY);

  tft.setTextSize(4);

  if (value < 60)
    tft.setTextColor(ILI9341_GREEN);
  else if (value < 80)
    tft.setTextColor(ILI9341_YELLOW);
  else
    tft.setTextColor(ILI9341_RED);

  char txt[4];
  sprintf(txt, "%d", value);

  int16_t x1, y1;
  uint16_t w, h;

  tft.getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
  tft.setCursor((240 - w) / 2, 285);
  tft.print(txt);
}

void setup()
{
  Serial.begin(115200);

  pinMode(TOUCH_CS,OUTPUT);
  digitalWrite(TOUCH_CS,HIGH);

  tft.begin();

  tft.setRotation(0);

  drawGauge();

  updateValue(0);
}
void loop()
{
  if (Serial.available())
  {
    int target = Serial.parseInt();

    target = constrain(target, 0, 100);

    if (target > currentValue)
    {
      for (int i = currentValue; i <= target; i++)
      {
        updateValue(i);
        delay(3);
      }
    }
    else
    {
      for (int i = currentValue; i >= target; i--)
      {
        updateValue(i);
        delay(3);
      }
    }

currentValue = target;
previousValue = target;

drawGauge();
drawNeedle(target, ILI9341_CYAN);
drawValue(target);

while (Serial.available())
  Serial.read();
  }
}
