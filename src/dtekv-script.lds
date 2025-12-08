/* Länkarskriptet talar om för länken hur minnet på DTEK-V ska se ut. */
OUTPUT_FORMAT("elf32-littleriscv", "elf32-littleriscv", "elf32-littleriscv")
OUTPUT_ARCH(riscv)

ENTRY(_start)
STARTUP(boot.o)

MEMORY
{
    HUVUDRAM (xrw) : ORIGIN = 0x00000000, LENGTH = 32M
}

SECTIONS
{
   stackstorlek_bytes = DEFINED(stackstorlek_bytes) ? stackstorlek_bytes : 0x100000;
   PROVIDE(__stack_size = stackstorlek_bytes);
   heapstorlek_bytes = DEFINED(heapstorlek_bytes) ? heapstorlek_bytes : 0x800;
   PROVIDE(__heap_size = heapstorlek_bytes);

   /* Körkod placeras från adress 0. */
   . = ORIGIN(HUVUDRAM);
   .text : { *(.text*) }

   /* Initierad data och smådata hamnar direkt efter .text. */
   .data : {
        *(.data*)
        PROVIDE(__global_pointer = . + 0x800);
        *(.sdata*)
   }

   /* Oinitierade variabler och konstanter. */
   .bss : { *(.bss) }
   .rodata : { *(.rodata) }
   .comment : { *(.comment) }

   /* Stacken läggs sist i RAM-området. */
   .stack :  {
        PROVIDE(_stack_begin = .);
        . = ALIGN(4);
        . += stackstorlek_bytes;
        PROVIDE(_stack_end = .);
    }
}
