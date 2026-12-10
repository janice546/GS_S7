// GS_ITS_Probeklausur.pdf - Aufgabe 2
#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)
_Static_assert(sizeof(void *) == 4, "32-bit target required");
struct Mem {
   char padding_start[104];
   uint32_t a[3];
   uint8_t b;
   uint32_t *c[2];
   uint32_t **d;
};

static struct Mem mem;

static void init_mem(void) {
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start); idx++) {
       mem.padding_start[idx] = 0xff;
   }
   mem.a[0] = 1;
   mem.a[1] = 0;
   mem.a[2] = 3;
   mem.b = 0xF;
   mem.c[0] = mem.a+1;
   mem.c[1] = *&mem.a;
   mem.d = mem.c+1;
}

void memorymap_probe_its(void) {
   init_mem();
   printf("\nWS probe_its - reale RAM-Adressen\n");
   printf("&a = 0x%x\n", (unsigned int)(uintptr_t)&mem.a);
   printf("&b = 0x%x\n", (unsigned int)(uintptr_t)&mem.b);
   printf("&c = 0x%x\n", (unsigned int)(uintptr_t)&mem.c);
   printf("&d = 0x%x\n", (unsigned int)(uintptr_t)&mem.d);
   printf("\nProgrammausgabe:\n");
   printf("%d %d\n",
          (int)((int) sizeof(mem.a)),
          (int)((int) sizeof(mem.d)));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)(mem.b+1),
          (unsigned int)(mem.c+1),
          (unsigned int)(mem.d));
   printf("%d %d %d\n",
          (int)(mem.a[0]),
          (int)(*(mem.a+1)),
          (int)(mem.a[1]+1));
   printf("0x%x 0x%x 0x%x\n",
          (unsigned int)((int)*mem.c[1] - 1),
          (unsigned int)(((int)&mem.c[1])-1),
          (unsigned int)((&mem.c[1]-1)));
   printf("%d\n",
          (int)((int)**mem.d+2));
   // Breakpoint hier oder in main.c nach dem Aufruf setzen.
}
// NOLINTEND(readability-magic-numbers, readability-identifier-length)
