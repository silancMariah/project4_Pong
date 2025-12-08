/*
 * gameover.c
 * Grafiken för game-over view samt vinnarteckning.
 * Silan Cetinkaya: bokstavssprites och logik för vinnare/draw.
 * Zeynep Öztürk: såg till att scoredata från input/timer nådde hit korrekt.
 */
#include "gameover.h"
#include "graphics.h"
#include "game.h"
#include "animation.h"
#include <stddef.h>


void drawGameOverScreen() {
    clearScreen(0); // svart
    drawGameOverIcon(150, 150);
}

void drawTheWinner(){
    int winnerY = 75; // start y för vinnaren, under "OVER"
    int winnerX = 50;       // start x, justera efter smak
    //Om vänster vinner
    if (leftScore.value > rightScore.value){
        //LEFT
        drawLetter('L',winnerX+6,winnerY,14, 4);
        drawLetter('E',winnerX+12,winnerY,14, 4);
        drawLetter('F',winnerX+18,winnerY,14, 4);   
        drawLetter('T',winnerX+24,winnerY,14, 4);

        //WINS
        drawLetter('W',winnerX+36,winnerY,14, 4);
        drawLetter('I',winnerX+42,winnerY,14, 4);
        drawLetter('N',winnerX+48,winnerY,14, 4);
        drawLetter('S',winnerX+56,winnerY,14, 4);  
    }
    else if(rightScore.value > leftScore.value){
        //RIGHT
        drawLetter('R',winnerX +6,winnerY,14, 4);
        drawLetter('I',winnerX+12,winnerY,14, 4);
        drawLetter('G',winnerX +18,winnerY,14, 4);
        drawLetter('H',winnerX +24,winnerY,14, 4); 
        drawLetter('T',winnerX +30,winnerY,14, 4);

        //WINS
        drawLetter('W',winnerX+36,winnerY,14, 4);
        drawLetter('I',winnerX+42,winnerY,14, 4);
        drawLetter('N',winnerX+48,winnerY,14, 4);
        drawLetter('S',winnerX+56,winnerY,14, 4);   
    }
    else{
        //DRAW
        drawLetter('D',winnerX+6,winnerY,14, 4);
        drawLetter('R',winnerX+12,winnerY,14, 4);
        drawLetter('A',winnerX+18,winnerY,14, 4);   
        drawLetter('W',winnerX+24,winnerY,14, 4);
    }
}

typedef struct {
    char letter;
    unsigned char rows[7];
} LetterGlyph;

static const LetterGlyph glyphs[] = {
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'D', {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}},
    {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
    {'F', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}},
    {'G', {0x0F, 0x10, 0x10, 0x13, 0x11, 0x11, 0x0F}},
    {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'I', {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}},
    {'N', {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}},
    {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}},
    {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
    {'T', {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}},
    {'W', {0x11, 0x11, 0x15, 0x15, 0x15, 0x15, 0x0A}}
};

void drawLetter(char letter, int x0, int y0, unsigned char color, unsigned char color2){
    if (!vga_buffer) return;

    char upper = (letter >= 'a' && letter <= 'z') ? (char)(letter - 'a' + 'A') : letter;
    const LetterGlyph *glyph = NULL;

    for (size_t i = 0; i < sizeof(glyphs) / sizeof(glyphs[0]); ++i) {
        if (glyphs[i].letter == upper) {
            glyph = &glyphs[i];
            break;
        }
    }

    if (!glyph) return;

    for (int row = 0; row < 7; ++row) {
        unsigned char pattern = glyph->rows[row];
        for (int col = 0; col < 5; ++col) {
            unsigned char pixelColor = (pattern & (1 << (4 - col))) ? color : color2;
            putPixel(x0 + col, y0 + row, pixelColor);
        }
        putPixel(x0 + 5, y0 + row, color2);
    }
}
