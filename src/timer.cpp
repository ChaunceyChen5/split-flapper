#include <Arduino.h>

#include "config.h"
#include "timer.h"
#include "buzzer.h"

int remainingSeconds = 0;
int timerState = IDLE;

unsigned long lastTickTime = 0;

void timerStart(int seconds)
{
    remainingSeconds = seconds;
    timerState = RUNNING;

    lastTickTime = millis();

    buzzerStop();
}

void timerReset()
{
    remainingSeconds = 0;
    timerState = IDLE;

    buzzerStop();
}

void timerUpdate()
{
    if (timerState != RUNNING)
    {
        return;
    }

    if (millis() - lastTickTime >= 1000)
    {
        lastTickTime = lastTickTime + 1000;

        if (remainingSeconds > 0)
        {
            remainingSeconds--;
        }

        if (remainingSeconds <= 0)
        {
            remainingSeconds = 0;
            timerState = FINISHED;

            buzzerBeepOneSecond();
        }
    }
}