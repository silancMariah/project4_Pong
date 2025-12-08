#ifndef PADDLE_H
#define PADDLE_H

/*
 * paddle.h
 * Struktur och prototyper för paddlar.
 * Silan Cetinkaya: datastruktur och signaturer.
 * Zeynep Öztürk: såg till att inputdelen använder headern.
 */

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Paddle;

void movePaddle(Paddle *p, int delta);

#endif
