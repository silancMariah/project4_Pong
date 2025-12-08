/*
 * ball.h
 * Publika definitioner för bollens data och funktioner.
 * Silan Cetinkaya: datastruktur och API.
 * Zeynep Öztürk: kopplingar mot input/timerlogik.
 */
#ifndef BALL_H
#define BALL_H

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int size;
} Ball;

void updateBall(Ball* b);
void drawBallPattern(int x, int y);
void printBall(const Ball *b);


#endif
