#ifndef GAMEOVER_H
#define GAMEOVER_H

/*
 * gameover.h
 * Publika funktioner för game-over-vyn.
 * Silan Cetinkaya: deklarationer och vinnargrafik.
 * Zeynep Öztürk: samspel med score-input.
 */


void drawGameOverScreen(); 
void drawTheWinner();
void drawLetter(char letter, int x0, int y0, unsigned char color, unsigned char color2);


#endif
