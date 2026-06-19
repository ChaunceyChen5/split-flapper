#ifndef TIMER
#define TIMER

extern int remainingSeconds;
extern int timerState;

void timerStart(int seconds);
void timerReset();
void timerUpdate();

#endif