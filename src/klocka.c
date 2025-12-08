/*
 * klocka.c
 * Hårdvarunära timer (DTEK-V register) och en mjukvaruvariant för simulering.
 * Zeynep Öztürk: skrev registerhanteringen och mjukvarufallbacken.
 * Silan Cetinkaya: kopplade funktionerna till TimerDisplay och spel-loopen.
 */
#include <stdio.h>
#include <stdint.h>
#include "klocka.h"

/* If you compile on hardware with the real timer, define USE_REAL_TIMER.
   Otherwise a host-safe software timer is used so the program can run
   without accessing memory-mapped IO. */
#ifdef USE_REAL_TIMER

//Basfrekvensen hos TIMER 30MHz
#define BAS_FREK 30000000

#ifndef TIMER_BASE_ADDR
#define TIMER_BASE_ADDR 0x04000020
#endif

//Register-offsets (från STATUS-registret som bas)
#define TMR_STAT_ADDR  (TIMER_BASE_ADDR + 0x0)
#define TMR_CTRL_ADDR  (TIMER_BASE_ADDR + 0x4)
#define TMR_PERLO_ADDR (TIMER_BASE_ADDR + 0x8)
#define TMR_PERHI_ADDR (TIMER_BASE_ADDR + 0xC)
#define TMR_SNAPL_ADDR (TIMER_BASE_ADDR + 0x10)
#define TMR_SNAPH_ADDR (TIMER_BASE_ADDR + 0x14)

#define REG16(addr) ((volatile unsigned short *)(addr))

//Skapar pekare för dessa register: periodL,periodH, Control, Status, SNAPL och SNAPH
static volatile unsigned short *TMR1_PERLO = REG16(TMR_PERLO_ADDR);
static volatile unsigned short *TMR1_PERHI = REG16(TMR_PERHI_ADDR);
static volatile unsigned short *TMR1_CTRL = REG16(TMR_CTRL_ADDR);
static volatile unsigned short *TMR1_STAT = REG16(TMR_STAT_ADDR);
static volatile unsigned short *TMR1_SNAPL = REG16(TMR_SNAPL_ADDR);
static volatile unsigned short *TMR1_SNAPH = REG16(TMR_SNAPH_ADDR);

/*Här bestämmer vi antal cyklar 30 skeunder motsvarar och
och sätter CONT=0 så att räknaren stoppas när den nått noll*/
void Tid(){
    /*Beräknar period vilket är basfrekvens 
    gånger 30 -1 (tar bort nollcykeln)*/
    unsigned int period=(BAS_FREK*30)-1;

    *(TMR1_PERLO) = period & 0xFFFF;
    *(TMR1_PERHI) = period >> 16;  
    // Bit 0=0
    *(TMR1_CTRL) = 0x0;
}

//Startar tiden
void StartaTid(){
    // nollställ statusflaggan innan start så vi inte ser en gammal timeout
    *TMR1_STAT = 0;
    //lägg till 0100 till TMR_CTRL
    *(TMR1_CTRL) |= 0x4;
}

//Stoppar tiden 
void StoppaTid(){
    //lägger till 1000 till TMR1_CTRL
    *(TMR1_CTRL) = *(TMR1_CTRL)| 0x8;
}

//Bestämer förflutna sekunder 
int getSecondElapsed(){
    
    unsigned int low = *TMR1_SNAPL;
    unsigned int high=*TMR1_SNAPH; 
    //Kombinerar låg och hög bitarna så att det blir sammanlagd 32 bitar
    unsigned int current = (high << 16) |low; 
    //Beräknar igen antal perioden
    unsigned int period = (BAS_FREK*30)-1; 
    //Antal cyklar som har passerats 
    unsigned int elapsed_cyklar= period-current; 
    //Returnerar antal sekunder som är förflutna
    return elapsed_cyklar /BAS_FREK;
}

//Ser om timern fungerar 
int TestaTimer(){
    //Timern är klar 
    if((*TMR1_STAT) & 0x1){
        (*TMR1_STAT)=0;
        return(1);
    }
    else 
    //Timern är inte klar 
    return(0);
}

#else

/* Enkel mjukvarutimer när vi kör utan hårdvara/OS-stöd.
   Inkrementerar ett enkelt tick-räknare varje gång tiden frågas. */
static unsigned int fake_ticks = 0;
static int running = 0;

void Tid(){
    fake_ticks = 0;
    running = 0;
}

void StartaTid(){
    fake_ticks = 0;
    running = 1;
}

void StoppaTid(){
    running = 0;
}

int getSecondElapsed(){
    if (!running) return 0;
    fake_ticks++;
    /* Anta ~60 uppdateringar per sekund; avrunda nedåt. */
    return (int)(fake_ticks / 60);
}

int TestaTimer(){
    if (!running) return 0;
    /* Inga automatiska timeouts i mjukvaruläge. */
    return 0;
}

#endif
