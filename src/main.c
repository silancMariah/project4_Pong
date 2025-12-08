/*
 * main.c
 * Programstart och hela spel-loopen (meny → spel → game-over).
 * Silan Cetinkaya: strukturerade state-maskinen, rendering och score/logik.
 * Zeynep Öztürk: kopplade in hårdvaruinput/timer och såg till att allt synkade.
 */
#include "graphics.h"
#include "paddle.h"
#include "ball.h"
#include "game.h"
#include "gameover.h"
#include "points.h"
#include "klocka.h"
#include "timer.h"
#include "input.h"
#include "animation.h"
#include <stdio.h>

#define HUD_COLOR 14

typedef enum {
  STATE_WAITING,
  STATE_PLAYING,
  STATE_GAME_OVER
} GameLoopState;

#ifdef __riscv
void handle_interrupt(void) __attribute__((interrupt));
#else
void handle_interrupt(void);
#endif
void handle_interrupt(void) {
  // No interrupts used in this project
}

static void delay(void);
static void drawControlPanel(unsigned short switches);
static void drawText(const char *text, int x, int y, unsigned char color, unsigned char shadow);
static void setupActors(Paddle *left, Paddle *right, Ball *ball);
static void enterIdleState(Paddle *left, Paddle *right, Ball *ball, TimerDisplay *timer);
static void startMatch(Paddle *left, Paddle *right, Ball *ball, TimerDisplay *timer);

static void delay(void)
{
  for (volatile int i = 0; i < 200000; i++)
  {
  }
}

static void drawText(const char *text, int x, int y, unsigned char color, unsigned char shadow)
{
  if (!text) return;
  while (*text)
  {
    if (*text == ' ')
    {
      x += 6;
    }
    else
    {
      drawLetter(*text, x, y, color, shadow);
      x += 6;
    }
    text++;
  }
}

static void drawControlPanel(unsigned short switches)
{
  drawPlayButton(40, 210, (switches & SWITCH_PLAY_BUTTON) != 0);
  drawPauseButton(100, 210, (switches & SWITCH_PAUSE_BUTTON) != 0);
  drawStopButton(160, 210, (switches & SWITCH_STOP_BUTTON) != 0);
}

static void setupActors(Paddle *left, Paddle *right, Ball *ball)
{
  if (!left || !right || !ball) return;

  left->width = 10;
  left->height = 60;
  left->x = 20;
  left->y = (SCREEN_HEIGHT - left->height) / 2;

  right->width = 10;
  right->height = 60;
  right->x = SCREEN_WIDTH - 20 - right->width;
  right->y = (SCREEN_HEIGHT - right->height) / 2;

  ball->size = 5;
  ball->x = SCREEN_WIDTH / 2 - ball->size / 2;
  ball->y = SCREEN_HEIGHT / 2 - ball->size / 2;
  ball->dx = 2;
  ball->dy = 1;
}

static void enterIdleState(Paddle *left, Paddle *right, Ball *ball, TimerDisplay *timer)
{
  setupActors(left, right, ball);
  initGameScore();
  resetTimerDisplay(timer);
}

static void startMatch(Paddle *left, Paddle *right, Ball *ball, TimerDisplay *timer)
{
  enterIdleState(left, right, ball, timer);
  Tid();
  StartaTid();
}

int main(void)
{
#ifdef DEBUG_LOG
  fprintf(stderr, "main start\n");
#endif
  Paddle left;
  Paddle right;
  Ball ball;
  TimerDisplay timer;
  GameLoopState state = STATE_WAITING;
  unsigned short previousSwitches = 0;

  initTimerDisplay(&timer, 0, 10, 10);
  enterIdleState(&left, &right, &ball, &timer);
#ifdef DEBUG_LOG
  fprintf(stderr, "enter idle\n");
#endif

  while (1)
  {
    unsigned short switches = readSwitchState();
    unsigned short risingEdges = switches & (unsigned short)(~previousSwitches);
    int playEdge = (risingEdges & SWITCH_PLAY_BUTTON) != 0;
    int stopEdge = (risingEdges & SWITCH_STOP_BUTTON) != 0;
    int pauseHeld = (switches & SWITCH_PAUSE_BUTTON) != 0;

    if (state == STATE_WAITING)
    {
      clearScreen(0);
      drawGame(136, 30);
      drawPaddle(&left, 7);
      drawPaddle(&right, 7);
      drawBallPattern(ball.x, ball.y);
      drawScore(&leftScore);
      drawScore(&rightScore);
      drawTimerDisplay(&timer);
      drawText("PLAY=SW4", 90, 120, HUD_COLOR, 0);
      drawText("PAUSE=SW5", 90, 130, HUD_COLOR, 0);
      drawText("STOP=SW6", 90, 140, HUD_COLOR, 0);
      drawControlPanel(switches);
      movePaddles(&left, &right, switches);

      if (playEdge)
      {
        startMatch(&left, &right, &ball, &timer);
        state = STATE_PLAYING;
      }
    }
    else if (state == STATE_PLAYING)
    {
      if (stopEdge)
      {
        StoppaTid();
        enterIdleState(&left, &right, &ball, &timer);
        state = STATE_WAITING;
        previousSwitches = switches;
        continue;
      }

      clearScreen(0);

      if (pauseHeld)
      {
        drawText("PAUSED", 120, 100, HUD_COLOR, 0);
      }
      else
      {
        updateBall(&ball);
        updateCollision(&ball, &left, &right);
        handleScore(&ball);
        movePaddles(&left, &right, switches);
      }

      drawPaddle(&left, 7);
      drawPaddle(&right, 7);
      drawBallPattern(ball.x, ball.y);
      drawScore(&leftScore);
      drawScore(&rightScore);
      updateTimerDisplay(&timer);
      drawTimerDisplay(&timer);
      drawControlPanel(switches);

      if (gameHasWinner())
      {
        StoppaTid();
        state = STATE_GAME_OVER;
      }
#ifndef DISABLE_TIMER_EXIT
      else if (TestaTimer())
      {
        StoppaTid();
        state = STATE_GAME_OVER;
      }
#endif
    }
    else
    {
      drawGameOverScreen();
      drawTheWinner();
      drawScore(&leftScore);
      drawScore(&rightScore);
      drawText("PLAY=REMATCH", 60, 40, HUD_COLOR, 0);
      drawText("STOP=MENU", 90, 60, HUD_COLOR, 0);
      drawControlPanel(switches);

      if (playEdge)
      {
        startMatch(&left, &right, &ball, &timer);
        state = STATE_PLAYING;
      }
      else if (stopEdge)
      {
        enterIdleState(&left, &right, &ball, &timer);
        state = STATE_WAITING;
      }
    }

#ifdef VGA_SIMULATION
    presentFrame();
#endif
    delay();
    previousSwitches = switches;
  }

  return 0;
}
