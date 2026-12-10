// Klausur_GS_TI_WS_2019_Version_2.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   uint16_t a[3];
   uint16_t *b[3];
   char c;
   uint16_t **d;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
       mem.padding_start[idx] = 0xff;
   }
   mem.a[0] = 0;
   mem.a[1] = 1;
   mem.a[2] = 2;
   mem.b[0] = mem.a+1;
   mem.b[1] = (uint16_t *)(uintptr_t)2;
   mem.b[2] = mem.a;
   mem.c = (char)0xFF;
   mem.d = mem.b+2;
}

void memorymap_2019(void) {
   init_mem();
   printf("\nWS 2019 - reale RAM-Adressen\n");
   printf("&a = 0x%x\n", (unsigned int)(uintptr_t)&mem.a);
   printf("&b = 0x%x\n", (unsigned int)(uintptr_t)&mem.b);
   printf("&c = 0x%x\n", (unsigned int)(uintptr_t)&mem.c);
   printf("&d = 0x%x\n", (unsigned int)(uintptr_t)&mem.d);
   printf("\nProgrammausgabe:\n");
   printf("%d %d\n",
          (int)((int) sizeof(mem.a)),
          (int)((int) sizeof(mem.d)));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int) mem.c-1),
          (unsigned int)((int) &mem.c),
          (unsigned int)((int) mem.b));
   printf("%d %d %d\n",
          (int)(mem.a[0]),
          (int)(*(mem.a+1)),
          (int)(mem.a[2]+1));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int)(*mem.b[2] + 1)),
          (unsigned int)(((int)&mem.b[2])-1),
          (unsigned int)((int) (&mem.b[1]-1)));
   printf("0x%x\n",
          (unsigned int)((int)**mem.d+3));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
