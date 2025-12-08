/*
 * ball.c
 * Enkel bolluppdatering och rendering.
 * Silan Cetinkaya: bollfysik, mönster och ritytor.
 * Zeynep Öztürk: synkade bolluppdatering mot input och timers.
 */

#include "ball.h"
#include "graphics.h"
#include <stdio.h>

#define BALL_COLOR 7
#define BALL_PATTERN_SIZE 5

/* Enkel 5x5 boll som används av drawBallPattern(). */
static const unsigned char ballPattern[BALL_PATTERN_SIZE][BALL_PATTERN_SIZE] = {
    {0, 1, 1, 1, 0},
    {1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1},
    {0, 1, 1, 1, 0},
};

void drawBallPattern(int x, int y)
{
    for (int row = 0; row < BALL_PATTERN_SIZE; row++)
    {
        for (int col = 0; col < BALL_PATTERN_SIZE; col++)
        {
            if (ballPattern[row][col])
            {
                putPixel(x + col, y + row, BALL_COLOR);
            }
        }
    }
}

void updateBall(Ball *b)
{
    if (!b)
        return;

    b->x += b->dx;
    b->y += b->dy;

    if (b->y < 0)
    {
        b->y = 0;
        b->dy = -b->dy;
    }
    else if (b->y + b->size >= SCREEN_HEIGHT)
    {
        b->y = SCREEN_HEIGHT - b->size;
        b->dy = -b->dy;
    }
}

void printBall(const Ball *b)
{
    if (!b)
        return;
}
