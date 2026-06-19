#include <Arduino.h>

#include "config.h"
#include "display.h"
#include "buttons.h"
#include "buzzer.h"
#include "timer.h"

void setup()
{
    Serial.begin(115200);

    displayInit();
    buttonsInit();
    buzzerInit();

    displayShowTime(remainingSeconds, timerState);

    Serial.println("System Ready");
}

void loop()
{
    int button = buttonsUpdate();

    if (button == BUTTON_1)
    {
        Serial.println("Button 1");

        // 测试用：10秒
        timerStart(10);

        // 正式用：1分钟
        // timerStart(60);
    }
    else if (button == BUTTON_2)
    {
        Serial.println("Button 2");

        // 测试用：20秒
        timerStart(20);

        // 正式用：10分钟
        // timerStart(10 * 60);
    }
    else if (button == BUTTON_3)
    {
        Serial.println("Button 3");

        // 测试用：30秒
        timerStart(30);

        // 正式用：45分钟
        // timerStart(45 * 60);
    }
    else if (button == BUTTON_4)
    {
        Serial.println("Button 4 Reset");
        timerReset();
    }

    timerUpdate();

    displayShowTime(remainingSeconds, timerState);
}