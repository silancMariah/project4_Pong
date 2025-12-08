#ifndef POINTS_H
#define POINTS_H

/*
 * points.h
 * Publika typer/funktioner för poängtavlan.
 * Silan Cetinkaya: Score-struktur och API.
 * Zeynep Öztürk: såg till att övrig kod använder headern korrekt.
 */

typedef struct {
    int value; 
    int x;
    int y;
} Score;

void drawDigits(int digit, int x, int y);
void initScore(Score* score, int x, int y);
void updateScore(Score* score);
void drawScore(const Score* score);
#endif
