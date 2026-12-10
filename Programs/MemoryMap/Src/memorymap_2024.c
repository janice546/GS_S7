// Klausur_GS_ITS_WS_2024.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   uint8_t a[3];
   uint32_t b;
   uint8_t *c[2];
   uint8_t **d;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
       mem.padding_start[idx] = 0xff;
   }
   mem.a[0] = 1;
   mem.a[1] = 2;
   mem.a[2] = 3;
   mem.b = 0xFF;
   mem.c[0] = mem.a;
   mem.c[1] = mem.a+2;
   mem.d = mem.c;
}

void memorymap_2024(void) {
   init_mem();
   printf("\nWS 2024 - reale RAM-Adressen\n");
   printf("&a = 0x%x\n", (unsigned int)(uintptr_t)&mem.a);
   printf("&b = 0x%x\n", (unsigned int)(uintptr_t)&mem.b);
   printf("&c = 0x%x\n", (unsigned int)(uintptr_t)&mem.c);
   printf("&d = 0x%x\n", (unsigned int)(uintptr_t)&mem.d);
   printf("\nProgrammausgabe:\n");
   printf("%d %d\n",
          (int)((int) sizeof(mem.a)),
          (int)((int) sizeof(mem.c)));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int) mem.b+1),
          (unsigned int)(((int)mem.c)+1),
          (unsigned int)((int)(mem.c+1)));
   printf("%d %d %d\n",
          (int)(mem.a[0]),
          (int)(*(mem.a+1)),
          (int)(mem.a[2]+1));
   printf("0x%x\n",
          (unsigned int)((int) **mem.d+1));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
