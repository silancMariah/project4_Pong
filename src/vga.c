/*
 * vga.c
 * Hanterar baspekaren till videominnet för både hårdvara och simulering.
 * Silan Cetinkaya: struktur och simulatorsupport.
 * Zeynep Öztürk: hårdvaruadresser och USE_REAL_VGA-koppling.
 */
#include "graphics.h"

#ifndef VGA_BASE_ADDR
#define VGA_BASE_ADDR 0x08000000
#endif

#ifdef VGA_SIMULATION
/* Simulerad buffer för utveckling på värdmaskin. */
static unsigned char host_vga_buffer[SCREEN_WIDTH * SCREEN_HEIGHT];
volatile unsigned char *vga_buffer = host_vga_buffer;
#else
/* Skriv direkt till hårdvarans VGA-minne när vi kör på kortet. */
volatile unsigned char *vga_buffer = (volatile unsigned char *)VGA_BASE_ADDR;
#endif
