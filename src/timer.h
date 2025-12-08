#ifndef TIMER_DISPLAY_H
#define TIMER_DISPLAY_H

/*
 * timer.h
 * Publika funktioner/struct för matchklockan.
 * Silan Cetinkaya: TimerDisplay-API.
 * Zeynep Öztürk: såg till att klocka.c/timerrutiner exponeras här.
 */

typedef struct {
    int value;   // sekunder kvar
    int x;
    int y;
} TimerDisplay;

void initTimerDisplay(TimerDisplay* t, int startValue, int x, int y);
void updateTimerDisplay(TimerDisplay* t);
void drawTimerDisplay(const TimerDisplay* t);
void tickTimerDisplay(TimerDisplay* t);
void resetTimerDisplay(TimerDisplay* t);


#endif
