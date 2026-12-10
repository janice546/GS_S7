#include "init.h"
#include "stm32f4xx_hal.h"
#include "memorymap.h"

int main(void) {
   initITSboard();

   // memorymap_vorlesung();
   // memorymap_2016(); //geübt am 10.12.
    memorymap_2017();
   // memorymap_2018();
   // memorymap_2019();
   // memorymap_2022();
   // memorymap_2023();
   // memorymap_2024();
   // memorymap_2025();
   // memorymap_probe_2019();
   // memorymap_probe_its();

   while (1) {
      HAL_Delay(10000);
   }
}
