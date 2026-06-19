#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "display.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void displayInit()
{
    Wire.begin(OLED_SDA, OLED_SCL);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR))
    {
        Serial.println("OLED Failed");
        while (1)
        {
            delay(100);
        }
    }

    display.clearDisplay();
    display.display();
}

void displayShowTime(int remainingSeconds, int timerState)
{
    int minutes = remainingSeconds / 60;
    int seconds = remainingSeconds % 60;

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(1);
    display.setCursor(0, 0);

    if (timerState == IDLE)
    {
        display.println("Timer Ready");
    }
    else if (timerState == RUNNING)
    {
        display.println("Counting Down");
    }
    else if (timerState == FINISHED)
    {
        display.println("Time Finished");
    }

    display.setTextSize(3);
    display.setCursor(18, 24);

    if (minutes < 10)
    {
        display.print("0");
    }

    display.print(minutes);
    display.print(":");

    if (seconds < 10)
    {
        display.print("0");
    }

    display.print(seconds);

    display.display();
}