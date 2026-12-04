
#include "stm32l476xx.h"


// Function implemented in clock.c
void clock_init_80mhz(void);

// Initialize servo timer after clock setup
void servo_init(void);

//Enables automatic servo sweeping
void servo_start_sweep(void);

int main(void)
{

	clock_init_80mhz();

	servo_init();

	servo_start_sweep();

  while (1)
  {


  }

}
