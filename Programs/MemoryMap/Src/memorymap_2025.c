// Klausur_GS_ITS_WS_2025.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   uint16_t a[5];
   char b;
   uint16_t *c[2];
   uint16_t **d;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
       mem.padding_start[idx] = 0xff;
   }
   mem.a[0] = 1;
   mem.a[1] = 2;
   mem.a[2] = 3;
   mem.a[3] = 4;
   mem.a[4] = 5;
   mem.b = 'B' - 'A' + 4;
   mem.c[0] = mem.a;
   mem.c[1] = &mem.a[3]-1;
   mem.d = mem.c+1;
}

void memorymap_2025(void) {
   init_mem();
   printf("\nWS 2025 - reale RAM-Adressen\n");
   printf("&a = 0x%x\n", (unsigned int)(uintptr_t)&mem.a);
   printf("&b = 0x%x\n", (unsigned int)(uintptr_t)&mem.b);
   printf("&c = 0x%x\n", (unsigned int)(uintptr_t)&mem.c);
   printf("&d = 0x%x\n", (unsigned int)(uintptr_t)&mem.d);
   printf("\nProgrammausgabe:\n");
   printf("0x%x 0x%x\n",
          (unsigned int)(sizeof(mem.a)),
          (unsigned int)(sizeof(mem.b)));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int) mem.b),
          (unsigned int)((int) &mem.b),
          (unsigned int)((int) mem.c));
   printf("0x%x 0x%x 0x%x 0x%x\n",
          (unsigned int)(mem.a[0]),
          (unsigned int)(*(mem.a+1)),
          (unsigned int)(mem.a[2]+1),
          (unsigned int)((int)(*mem.d+1)));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)(*mem.c[1] - 1),
          (unsigned int)((int)(&mem.c[1]-1)),
          (unsigned int)((int)(*(&mem.c[1]-1))));
   printf("0x%x\n",
          (unsigned int)(**mem.d+1));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
