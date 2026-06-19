#include <Arduino.h>

#include "config.h"
#include "buzzer.h"

void buzzerInit()
{
    pinMode(BEEP_PIN, OUTPUT);
    digitalWrite(BEEP_PIN, LOW);
}

void buzzerBeepOneSecond()
{
    digitalWrite(BEEP_PIN, HIGH);
    delay(1000);
    digitalWrite(BEEP_PIN, LOW);
}

void buzzerStop()
{
    digitalWrite(BEEP_PIN, LOW);
}