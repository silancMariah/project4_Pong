#ifndef DTEKV_LIB_H
#define DTEKV_LIB_H

/*
 * dtekv-lib.h
 * Exponerar UART/trap-helper.
 * Silan Cetinkaya: prototyper och print-API.
 * Zeynep Öztürk: länkad mot boot.S och hårdvaru-anrop.
 */
void printc(char );
void print(char *);
void print_dec(unsigned int);
void print_hex32 ( unsigned int);
void handle_exception ( unsigned arg0, unsigned arg1, unsigned arg2, unsigned arg3, unsigned arg4, unsigned arg5, unsigned mcause, unsigned syscall_num );
int nextprime( int inval );

#endif
