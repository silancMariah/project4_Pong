#ifndef KLOCKA_H
#define KLOCKA_H

/*
 * klocka.h
 * Publika funktioner för timern.
 * Zeynep Öztürk: hårdvaruspecifik API.
 * Silan Cetinkaya: såg till att spel- och timerkod använder headern.
 */

void Tid();         // sätt timerlängd
void StartaTid();   // starta timern
void StoppaTid();   // stoppa timern
int getSecondElapsed(); // antal sekunder som passerat
int TestaTimer();   // returnerar 1 om klar, 0 om inte

#endif
