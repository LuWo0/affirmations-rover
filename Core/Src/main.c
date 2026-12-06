
#include "stm32l476xx.h"


// Function implemented in clock.c
void clock_init_80mhz(void);

// Initialize servo timer after clock setup
void servo_init(void);

//Enables automatic servo sweeping
void servo_start_sweep(void);

//Enables the TIM3 motor PWM
void motor_init(void);

int main(void)
{
	clock_init_80mhz();

	servo_init();

	servo_start_sweep();

	motor_init();

  while (1)
  {


  }

}
