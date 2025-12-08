/*
 * game.c
 * Kärnlogik för Pong: states, kollisioner och poäng.
 * Silan Cetinkaya: spel-loop-glue, poängsystem, kollisioner och vinnardetektion.
 * Zeynep Öztürk: integrerade input/timer-synk mot den här logiken.
 */
#include "game.h"
#include "graphics.h"

#define WINNING_SCORE 5

//Ökar poängen av varje spelare
Score leftScore;
Score rightScore;

void initGameScore(void)
{
    initScore(&leftScore, 50, 10);
    initScore(&rightScore, 200, 10);
}

static void resetBall(Ball *ball, int dir)
{
    if (!ball) return;

    const int speed = 2;
    ball->x = SCREEN_WIDTH / 2 - ball->size / 2;
    ball->y = SCREEN_HEIGHT / 2 - ball->size / 2;
    ball->dx = (dir >= 0) ? speed : -speed;   // skjut åt den sida som tappade bollen
    ball->dy = (dir >= 0) ? 1 : -1;
}

static int absInt(int v)
{
    return v < 0 ? -v : v;
}

static void bounceOffPaddle(Ball *ball, const Paddle *p, int direction)
{
    if (!ball || !p) return;

    int speed = absInt(ball->dx);
    if (speed < 2) speed = 2;

    int paddleCenter = p->y + p->height / 2;
    int ballCenter = ball->y + ball->size / 2;
    int offset = ballCenter - paddleCenter;

    ball->dx = direction * speed;
    ball->dy += offset / 8;
    if (ball->dy == 0) ball->dy = (offset >= 0) ? 1 : -1;

    if (direction > 0)
        ball->x = p->x + p->width;
    else
        ball->x = p->x - ball->size;
}

void handleScore(Ball *ball)
{
    if (!ball) return;

  if (ball->x <= 0){
    updateScore(&rightScore);
    resetBall(ball, 1);   // höger gjorde poäng, serva mot vänster
  }
  else if (ball->x + ball->size >= SCREEN_WIDTH){
    updateScore(&leftScore);
    resetBall(ball, -1);  // vänster gjorde poäng, serva mot höger
  }
}

/* Returnerar 1 om bollen (b) överlappar paddeln (p), annars 0 */
//Denna funktion kontroller om bollen träffar paddlar
int ballTouch(const Ball *b, const Paddle *p) {
    if (!b || !p) return 0;  // safety-check

    int bollVänster = b->x;
    int bollTopp = b->y;
    int bollHöger = b->x + b->size;
    int bollBotten = b->y + b->size;
  
//Samma sak för paddeln 
    int paddelVänster = p->x;
    int paddelTopp = p->y;
    int paddelHöger = p->x + p->width;
    int paddelBotten = p->y + p->height;

    if (bollHöger <= paddelVänster) return 0; // boll helt till vänster om paddel
    if (bollVänster >= paddelHöger) return 0; // boll helt till höger om paddel
    if (bollBotten <= paddelTopp) return 0; // boll helt ovanför paddel
    if (bollTopp >= paddelBotten) return 0; // boll helt under paddel

    return 1; // annars: överlapp
}

//Ändrar bollens riktningen när den träffar paddel
void updateCollision(Ball* ball, Paddle* left, Paddle* right){
    if (!ball || !left || !right) return;

    if (ballTouch(ball, left)){
        bounceOffPaddle(ball, left, 1);
        return;
    }

    if (ballTouch(ball,right)){
        bounceOffPaddle(ball, right, -1);
    }
}

int gameHasWinner(void)
{
    return (leftScore.value >= WINNING_SCORE) ||
           (rightScore.value >= WINNING_SCORE);
}
