#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include "paddle.h"

/*
 * input.h
 * Publika API:t för switchavläsning.
 * Zeynep Öztürk: maskkonstanter och funktioner.
 * Silan Cetinkaya: såg till att huvudloopen inkluderar headern korrekt.
 */

#define SWITCH_LEFT_DOWN   (1u << 0)
#define SWITCH_LEFT_UP     (1u << 1)
#define SWITCH_RIGHT_DOWN  (1u << 2)
#define SWITCH_RIGHT_UP    (1u << 3)
#define SWITCH_PLAY_BUTTON (1u << 4)
#define SWITCH_PAUSE_BUTTON (1u << 5)
#define SWITCH_STOP_BUTTON (1u << 6)

void movePaddles(Paddle *left, Paddle *right, unsigned short switchMask);
unsigned short readSwitchState(void);

#endif
