/**
 ******************************************************************************
 * @file    main.c
 * @author  Franz Korf
 * @brief   Programm zum Test der Memory Map Aufgaben.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "memorymap.h"
#include <stdint.h>
#include <stdio.h>

// Die struct sorgt dafür, dass die Variablen gemäß alignment im Speicher
// hintereinander abgelegt werden.
// padding am Anfang sorgt dafür, dass die erste Variable auf einer leicht
// lesbaren und auf die Aufgabenstellung übertragene Adresse liegt.
// Die memory Map kann man sich dann im memory View anschauen.

// NOLINTBEGIN(readability-magic-numbers, readability-identifier-length)

/*
 * Padding Bereiche müssen an Aufgabe angepasst werden, damit beim bei 
 * gut lesbaren Adressen startet.
*/

/*
 *   1. Aufgabe selbst ohne Hilfsmittel rechnen (!!)
 *   2. Anpassung des Programms an die Aufgabenstellung
 *   3. Kontrolle der Startadressen
 *      Bei Unterschieden zur Lösung stets folgende Frage stellen und beantworten:
 *        Liegt ein Problem in meiner Lösung oder im Programm vor?
 *        Programm oder Lösung anpassen
 *   4. Überprüfung im Memory View
 *      Bei Unterschieden zur Lösung stets folgende Frage stellen und beantworten:
 *        Liegt ein Problem in meiner Lösung oder im Programm vor?
 *   5. Überprüfung der printf Ausgabe
 *      Bei Unterschieden zur Lösung stets folgende Frage stellen und beantworten:
 *        Liegt ein Problem in meiner Lösung oder im Programm vor?
 */

struct Mem {
   char padding_start[104];
   int a[5];
   char padding_gap[0x100 - (5 * 4)];
   int *p[5];
   int **pp;
};

static struct Mem mem;

// Initialisierung des Speichers - der struct Mem - gemaess Aufgabenstellung
static void init_mem(void) {
   // Setze Padding-Bereiche auf 0xff
   for (unsigned int idx = 0; idx < sizeof(mem.padding_start) / sizeof(mem.padding_start[0]); idx++) {
      mem.padding_start[idx] = 0xff; // NOLINT(readability-magic-numbers)
   }
   for (unsigned int idx = 0; idx < sizeof(mem.padding_gap) / sizeof(mem.padding_gap[0]); idx++) {
      mem.padding_gap[idx] = 0xff; // NOLINT(readability-magic-numbers)
   }

   // Initialisierung von struct Mem gemäß Aufgabenstellung
   mem.a[0] = 0;
   mem.a[1] = 1;
   mem.a[2] = 2;
   mem.a[3] = 3;
   mem.a[4] = 4;
   
   mem.p[0] = mem.a;
   mem.p[1] = mem.a + 1;
   mem.p[2] = mem.a + 2;
   mem.p[3] = mem.a + 3;
   mem.p[4] = mem.a + 4;
   
   mem.pp = mem.p;
}

void memorymap_vorlesung(void) {

   init_mem();

   // Unterdrücke -Wformat Warnungen (Nicht zur Unterdrückung potentieller Bugs verwenden)



   // Ausgabe der Startadressen, den Inhalt der Memory Map schauen wir und um Memory View an
   printf("Es geht los bei 0x%x = \n", (unsigned int)(uintptr_t)(&mem));
   printf("a   = 0x%x\n", (unsigned int)(uintptr_t)(mem.a));       // a ist ein Array: Kein & Operator
   printf("p   = 0x%x\n", (unsigned int)(uintptr_t)(mem.p));       // p ist ein Array: Kein & Operator
   printf("&pp = 0x%x\n", (unsigned int)(uintptr_t)(&mem.pp));    // pp ist kein Array: & Operator notwendig

   // Anpassung der Ausgabe an struct Mem mem und hex Ausgabe
   printf("0x%x  0x%x  0x%x \n", (unsigned int)(uintptr_t)((mem.a)), (unsigned int)(uintptr_t)((mem.a)[1]), (unsigned int)(uintptr_t)(&(mem.a)[2]));
   printf("0x%x  0x%x  0x%x \n", (unsigned int)(uintptr_t)(*(mem.p)[0]), (unsigned int)(uintptr_t)((mem.p)[0]), (unsigned int)(uintptr_t)(&(mem.p)[0]));
   printf("0x%x  0x%x  0x%x \n", (unsigned int)(uintptr_t)(*((mem.p)[1]+2)), (unsigned int)(uintptr_t)((mem.p)+3), (unsigned int)(uintptr_t)(*(mem.p)));
   printf("0x%x  0x%x  0x%x \n", (unsigned int)(uintptr_t)(*(mem.pp)), (unsigned int)(uintptr_t)((mem.pp)), (unsigned int)(uintptr_t)((mem.pp)[0][4]));
   printf("0x%x  0x%x  0x%x \n", (unsigned int)(uintptr_t)(*(*((mem.pp)+1)+2)), (unsigned int)(uintptr_t)(&(mem.pp)), (unsigned int)(uintptr_t)(**(mem.pp)));



}
// EOF
