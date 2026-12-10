// Klausur_GS_TI_WS_2017.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   unsigned int a;
   int b;
   int c[3];
   int *x;
   int **y;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
      mem.padding_start[idx] = 0xff;
   }
   mem.a = (unsigned int)-1;
   mem.b = 2;
   mem.c[0] = 4;
   mem.c[1] = 5;
   mem.c[2] = 6;
   mem.x = mem.c;
   mem.y = &mem.x;
}

void memorymap_2017(void) {
   init_mem();
   printf("\nWS 2017 - reale RAM-Adressen\n");
   printf("&a = 0x%x\n", (unsigned int)(uintptr_t)&mem.a);
   printf("&b = 0x%x\n", (unsigned int)(uintptr_t)&mem.b);
   printf("&c = 0x%x\n", (unsigned int)(uintptr_t)&mem.c);
   printf("&x = 0x%x\n", (unsigned int)(uintptr_t)&mem.x);
   printf("&y = 0x%x\n", (unsigned int)(uintptr_t)&mem.y);
   printf("\nProgrammausgabe:\n");
   printf("%lu %lu\n",
          (unsigned long)(sizeof(char)),
          (unsigned long)(sizeof(char *)));
   printf("0x%x 0x%x 0x%x 0x%x\n",
          (unsigned int)(mem.a),
          (unsigned int)((int) &mem.b),
          (unsigned int)((int) mem.c),
          (unsigned int)(mem.c[1]));
   printf("0x%x 0x%x 0x%x 0x%x\n",
          (unsigned int)((int)(mem.c+1)),
          (unsigned int)((int)(mem.x+mem.b)),
          (unsigned int)((int) mem.y),
          (unsigned int)(**mem.y));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
