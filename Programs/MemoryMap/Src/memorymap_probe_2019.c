// Probeklausur_GS_TI_WS_2019.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   unsigned char f[3];
   uint16_t g;
   unsigned char *h[2];
   unsigned char **i;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
       mem.padding_start[idx] = 0xff;
   }
   mem.f[0] = 0;
   mem.f[1] = 1;
   mem.f[2] = 2;
   mem.g = 0xFF;
   mem.h[0] = (unsigned char *)&mem.g;
   mem.h[1] = mem.f+1;
   mem.i = &mem.h[1];
}

void memorymap_probe_2019(void) {
   init_mem();
   printf("\nWS probe_2019 - reale RAM-Adressen\n");
   printf("&f = 0x%x\n", (unsigned int)(uintptr_t)&mem.f);
   printf("&g = 0x%x\n", (unsigned int)(uintptr_t)&mem.g);
   printf("&h = 0x%x\n", (unsigned int)(uintptr_t)&mem.h);
   printf("&i = 0x%x\n", (unsigned int)(uintptr_t)&mem.i);
   printf("\nProgrammausgabe:\n");
   printf("%d %d\n",
          (int)((int) sizeof(mem.f)),
          (int)((int) sizeof(mem.h)));
   printf("%d %d\n",
          (int)((int) sizeof(mem.f+1)),
          (int)((int) sizeof(mem.f[1])));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int) mem.f+1),
          (unsigned int)((int) *mem.f),
          (unsigned int)((int) mem.g));
   printf("%d %d %d\n",
          (int)(mem.f[0]),
          (int)(*(mem.f+1)),
          (int)(mem.f[2]+1));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int)*mem.h[1] - 1),
          (unsigned int)(((int)&mem.h[1])-1),
          (unsigned int)((int) (&mem.h[1]-1)));
   printf("0x%x\n",
          (unsigned int)((int)**mem.i+6));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
