#ifndef ANIMATION_H
#define ANIMATION_H

/*
 * animation.h
 * Publika helpers för sprites.
 * Silan Cetinkaya: definierade API:t och spriteuppsättningen.
 * Zeynep Öztürk: såg till att input/status-knappar exponerades här.
 */

/* Publika helpers för sprites och enklare rendering. */
void printSprite16(const unsigned char sprite[16][16]);
void drawSprite16(int x, int y, const unsigned char sprite[16][16]);
void drawPig(int x, int y);
void drawHeart(int x, int y);
void drawGame(int x, int y);
void drawTeddy(int x, int y);
void drawGameOverIcon(int x, int y);
void drawBallSprite(int x, int y);
void drawPlayButton(int x, int y, int pressed);
void drawPauseButton(int x, int y, int pressed);
void drawStopButton(int x, int y, int pressed);

#endif
