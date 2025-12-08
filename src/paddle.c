/*
 * paddle.c
 * Håller paddlarna inom spelplanen och flyttar dem enligt input.
 * Silan Cetinkaya: skrev clamp-logiken och integrerade med grafiken.
 * Zeynep Öztürk: såg till att input-masken matar rätt delta till funktionen.
 */
#include "paddle.h"
#include "graphics.h"

static int clamp(int value, int min, int max)
{
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

void movePaddle(Paddle *p, int delta)
{
    if (!p) return;

    int maxY = SCREEN_HEIGHT - p->height;
    p->y = clamp(p->y + delta, 0, maxY);
}
