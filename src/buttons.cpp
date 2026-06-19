#include <Arduino.h>

#include "config.h"
#include "buttons.h"

// 消抖时间
#define DEBOUNCE_TIME 120

// 每个按键上一次读取到的状态
int sw1LastReading = HIGH;
int sw2LastReading = HIGH;
int sw3LastReading = HIGH;
int sw4LastReading = HIGH;

// 每个按键稳定后的状态
int sw1StableState = HIGH;
int sw2StableState = HIGH;
int sw3StableState = HIGH;
int sw4StableState = HIGH;

// 每个按键最后一次变化的时间
unsigned long sw1LastChangeTime = 0;
unsigned long sw2LastChangeTime = 0;
unsigned long sw3LastChangeTime = 0;
unsigned long sw4LastChangeTime = 0;

void buttonsInit()
{
    pinMode(SW1_PIN, INPUT);
    pinMode(SW2_PIN, INPUT);
    pinMode(SW3_PIN, INPUT);
    pinMode(SW4_PIN, INPUT);
}

// anxia
int checkButton(int pin, int *lastReading, int *stableState, unsigned long *lastChangeTime)
{
    int reading = digitalRead(pin);

    if (reading != *lastReading)
    {
        *lastChangeTime = millis();
        *lastReading = reading;
    }

    if (millis() - *lastChangeTime > DEBOUNCE_TIME)
    {
        if (reading != *stableState)
        {
            *stableState = reading;

            if (reading == LOW)
            {
                return 1;
            }
        }
    }

    return 0;
}

// 返回值：
// 0 = 没有按键
// 1 = 按键1
// 2 = 按键2
// 3 = 按键3
// 4 = 按键4
int buttonsUpdate()
{
    if (checkButton(SW1_PIN, &sw1LastReading, &sw1StableState, &sw1LastChangeTime))
    {
        return BUTTON_1;
    }

    if (checkButton(SW2_PIN, &sw2LastReading, &sw2StableState, &sw2LastChangeTime))
    {
        return BUTTON_2;
    }

    if (checkButton(SW3_PIN, &sw3LastReading, &sw3StableState, &sw3LastChangeTime))
    {
        return BUTTON_3;
    }

    //SW2 一直误触发。怀疑是上拉电阻虚焊先注释掉

 //   if (checkButton(SW4_PIN, &sw4LastReading, &sw4StableState, &sw4LastChangeTime))
 //   {
 //       return BUTTON_4;
 //   }

    return NO_BUTTON;
}