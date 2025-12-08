/*
 * dtekv-lib.c
 * UART-hjälp och trap-hantering.
 * Silan Cetinkaya: omstrukturering och debug-funktioner.
 * Zeynep Öztürk: såg till att boot.S anropar rätt trapfunktioner.
 */
#include "dtekv-lib.h"

#define DEBUG_UART_TX ((volatile unsigned int *)0x04000040)
#define DEBUG_UART_STATUS ((volatile unsigned int *)0x04000044)

void printc(char ch)
{
    /* Väntar tills min lilla serieport hinner med att sända nästa byte. */
    while (((*DEBUG_UART_STATUS) & 0xffff0000) == 0) { }
    *DEBUG_UART_TX = ch;
}

void print(char *s)
{
  while (*s != '\0')
  {
      printc(*s++);
  }
}

void print_dec(unsigned int x)
{
  unsigned delare = 1000000000;
  int skrivit_siffra = 0;
  do
  {
    int siffra = x / delare;
    if (siffra != 0)
      skrivit_siffra = 1;
    if (skrivit_siffra)
      printc((char)('0' + siffra));
    x -= (unsigned)siffra * delare;
    delare /= 10;
  } while (delare != 0);
  if (!skrivit_siffra)
    printc('0');
}

void print_hex32 ( unsigned int x)
{
  printc('0');
  printc('x');
  for (int i = 7; i >= 0; i--) {
    char halvbyte = (char)((x >> (i * 4)) & 0xf);
    if (halvbyte < 10)
      halvbyte += '0';
    else
      halvbyte += ('A' - 10);
    printc(halvbyte);
  }   
}

/* Min centrala felhanterare som boot-koden hoppar till. */
void handle_exception ( unsigned mepc_value, unsigned arg1, unsigned arg2, unsigned arg3,
                        unsigned arg4, unsigned arg5, unsigned mcause, unsigned syscall_num )
{
  switch (mcause)
    {
    case 0:
      print("\n[EXCEPTION] Instruction address misalignment. "); 
      break;
    case 2:
      print("\n[EXCEPTION] Illegal instruction. "); 
      break;
    case 11:
      if (syscall_num == 4)
	print((char*) mepc_value); 
      if (syscall_num == 11)
	printc((char)mepc_value);
      return ;
      break;
    default:
      print("\n[EXCEPTION] Unknown error. ");
      break;
    }
  
  print("Exception Address: ");
  print_hex32(mepc_value); printc('\n');
  while (1);
}

/*
 * nextprime
 *
 * Returnerar det första primtalet större än det angivna heltalet.
 * Parametern måste vara positiv.
 */
#define PRIME_FALSE   0
#define PRIME_TRUE    1
int nextprime( int inval )
{
   register int kandidat = 0;
   register int delare;
   register int hittat;

   if (inval < 3 )
   {
     if(inval <= 0) return(1);
     if(inval == 1) return(2);
     if(inval == 2) return(3);
   }
   else
   {
     kandidat = ( inval + 1 ) | 1 ;
   }

   for( hittat = PRIME_FALSE; hittat != PRIME_TRUE; kandidat += 2 )
   {
     for( delare = 3; delare <= (kandidat >> 1) + 1; delare += 1 )
     {
       hittat = PRIME_TRUE;
       if( (kandidat % delare) == 0 )
       {
         hittat = PRIME_FALSE;
         goto check_next_prime;
       }
     }
     check_next_prime:;
     if( hittat == PRIME_TRUE )
     {
       return( kandidat );
     } 
   }
   return( kandidat );
} 
