#ifndef GAME_H
#define GAME_H

/*
 * game.h
 * Deklarationer för spelpoäng, kollisioner och state-helpers.
 * Silan Cetinkaya: API design och score-structs.
 * Zeynep Öztürk: garanti att input/timerfunktioner kan inkluderas här.
 */

#include "ball.h"
#include "paddle.h"
#include "points.h"

extern Score leftScore;
extern Score rightScore;

void initGameScore(void);
void handleScore(Ball *ball);
int ballTouch(const Ball *b, const Paddle *p);
void updateCollision(Ball *ball, Paddle *left, Paddle *right);
int gameHasWinner(void);

#endif
