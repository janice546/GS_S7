// Klausur_1 GS TI WS 2016.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   unsigned int a[2];
   unsigned int b;
   unsigned int c;
   unsigned int *p[3];
   unsigned int **pp;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
       mem.padding_start[idx] = 0xff;
   }
   mem.a[0] = 9;
   mem.a[1] = 4;
   mem.b = 3;
   mem.c = (unsigned int)(uintptr_t)mem.a;
   mem.p[0] = &mem.b;
   mem.p[1] = mem.a;
   mem.p[2] = &mem.a[1];
   mem.pp = mem.p;
}

void memorymap_2016(void) {
   init_mem();
   printf("\nWS 2016 - reale RAM-Adressen\n");
   printf("&a = 0x%x\n", (unsigned int)(uintptr_t)&mem.a);
   printf("&b = 0x%x\n", (unsigned int)(uintptr_t)&mem.b);
   printf("&c = 0x%x\n", (unsigned int)(uintptr_t)&mem.c);
   printf("&p = 0x%x\n", (unsigned int)(uintptr_t)&mem.p);
   printf("&pp = 0x%x\n", (unsigned int)(uintptr_t)&mem.pp);
   printf("\nProgrammausgabe:\n");
   printf("0x%x           0x%x   0x%x\n",
          (unsigned int)((int) mem.a),
          (unsigned int)((int) mem.a[0]),
          (unsigned int)((int) mem.c));
   printf("0x%x           0x%x   0x%x\n",
          (unsigned int)((int) &mem.b),
          (unsigned int)((int) (mem.a+1)),
          (unsigned int)(((int) mem.a)+1));
   printf("0x%x           0x%x   0x%x\n",
          (unsigned int)((int) mem.p[1]),
          (unsigned int)((int) *(mem.p[1])),
          (unsigned int)((int) &(mem.p[1])));
   printf("0x%x           0x%x   0x%x\n",
          (unsigned int)((int) mem.pp),
          (unsigned int)((int) *mem.pp),
          (unsigned int)((int) **mem.p));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
