/*
 * Servo source file
 *
 */

#define SERVO_MIN_US 1000U
#define SERVO_MAX_US 2000U

#include "stm32l476xx.h"

//us stands for microseconds
//Current servo pulse width
static uint16_t sweep_pulse_us = 1475U;

//Pulse-width change at each sweep step
static int16_t sweep_step_us = 10;

void servo_init(void) {
	//Enables the GPIOA and peripheral clocks respectively
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

	//Sets PA8 to alternate function mode
	GPIOA->MODER &= ~(0x3UL << 16);
	GPIOA->MODER |= (0x2UL << 16);

	//Clears and sets the alt. function to PA8
	GPIOA->AFR[1] &= ~(0xFUL << 0);
	GPIOA->AFR[1] |= (1UL << 0);

	//Assuming the TIM1 clock is at 80 MHz
	TIM1->PSC = 79;
	TIM1->ARR = 19999;
	//Sets initial 1.5 ms pulse
	TIM1->CCR1 = 1500;

	//Capture/Compare Mode register (CCMR1)
	//Select channel 1 output mode (CC1S = 00)
	TIM1->CCMR1 &= ~(0x3UL << 0);

	//Clear OC1M bits [6:4] and bit 16
	TIM1->CCMR1 &= ~((0x7UL << 4) | (1UL << 16));

	//Selects PWM Mode 1 (OC1M = 0110)
	TIM1->CCMR1 |= (0x6UL << 4);

	//Enables preload bit for CCR1
	TIM1->CCMR1 |= (1UL << 3);

	//Enables preload bit for ARR
	/*Not necessary but useful in case
	 * the PWM frequency is changed while the timer is running*/
	TIM1->CR1 |= (1UL << 7);

	//Capture/Compare Enable Register (CCER)
	//Sets Channel 1's polarity to active high
	TIM1->CCER &= ~(1UL << 1);
	//Tells TIM1 that channel 1's normal output is enabled
	TIM1->CCER |= (1UL << 0);

	//Break and Dead-Time Register (BDTR)
	//Enables TIM1 Main Output (MOE)
	TIM1->BDTR |= (1UL << 15);

	//Event Generation Register (EGR)
	/*Allows software to generate timer events, automatically cleared by hardware.
	 * UG generates an update event that will transfer preloaded values into their active registers.
	 * UG is bit 0 */
	TIM1->EGR = (1UL << 0);

	//Clear the pending update interrupt flag (UIF)
	TIM1->SR &= ~(1UL << 0);

	//Starts TIM1 counter
	TIM1->CR1 |= (1UL << 0);
}

//If we decide to manually set pulse
void servo_set_pulse_us(uint16_t pulse_us) {

	//Limits the minimum pulse width
	if (pulse_us < 1000U) {
		pulse_us = 1000U;
	}

	//Limits the maximum pulse width
	if (pulse_us > 2000U) {
		pulse_us = 2000U;
	}

	//Updates the pulse width
	TIM1->CCR1 = pulse_us;

}

void servo_sweep_step(void) {
	//Calculates the next servo pulse width
	int32_t next_pulse = (int32_t) sweep_pulse_us + sweep_step_us;

	//Holds the upper endpoint and stops the wave
	if (next_pulse >= SERVO_MAX_US) {
		sweep_pulse_us = SERVO_MAX_US;
		TIM1->CCR1 = sweep_pulse_us;
		TIM1->DIER &= ~(1UL << 0);
		return;
	}

	//Holds the lower endpoint
	if (next_pulse <= SERVO_MIN_US) {
		next_pulse = SERVO_MIN_US;
	}

	//Stores the pulse width after checking limits
	sweep_pulse_us = (uint16_t) next_pulse;

	//Apply the new pulse width to TIM1 channel 1
	TIM1->CCR1 = sweep_pulse_us;
}

void TIM1_UP_TIM16_IRQHandler(void) {
	// Check whether TIM1 requested an update interrupt
	if (((TIM1->SR & TIM_SR_UIF) != 0UL)
			&& ((TIM1->DIER & TIM_DIER_UIE) != 0UL)) {
		// Clear the update interrupt flag (UIF)
		TIM1->SR &= ~TIM_SR_UIF;

		servo_sweep_step();
	}

	//Handle TIM16 if we use it in the future.
}

void servo_start_wave(void) {
	// Temporarily stop TIM1
	TIM1->CR1 &= ~TIM_CR1_CEN;

	//Clears count so next PWM period starts from zero
	TIM1->CNT = 0;

	// Disable TIM1 update interrupts during setup
	TIM1->DIER &= ~TIM_DIER_UIE;

	//Start the one-shot wave at 1000 us, stepping toward 2000 us
	sweep_pulse_us = SERVO_MIN_US;
	sweep_step_us = 10;
	TIM1->CCR1 = sweep_pulse_us;

	//Transfer the preloaded pulse into the active register
	TIM1->EGR = (1UL << 0);

	// Clear any pending TIM1 update flag
	TIM1->SR = ~TIM_SR_UIF;

	// Clear any pending NVIC request
	NVIC_ClearPendingIRQ(TIM1_UP_TIM16_IRQn);

	//Enables TIM1 update interrupt in NVIC
	NVIC_EnableIRQ(TIM1_UP_TIM16_IRQn);

	//UIE allows TIM1 to generate interrupt request
	TIM1->DIER |= (1UL << 0);

	//Restarts TIM1 counter
	TIM1->CR1 |= (1UL << 0);
}

