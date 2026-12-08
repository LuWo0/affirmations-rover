/*
 * motor.c
 *
 *  Created on: Dec 4, 2026
 *      Author: andre
 */

#include <stdio.h>
#include "stm32l476xx.h"

void motor_init(void) {
	//Enable GPIOA, GPIOB, GPIOC, and TIM3 clocks
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN
			| RCC_AHB2ENR_GPIOCEN;
	RCC->APB1ENR1 |= RCC_APB1ENR1_TIM3EN;

	//Clear PA6 and PA7 and set to alt function
	GPIOA->MODER &= ~(0x3UL << 12);
	GPIOA->MODER &= ~(0x3UL << 14);
	GPIOA->MODER |= (0x2UL << 12);
	GPIOA->MODER |= (0X2UL << 14);

	//Clears PA6 and PA7 alt. function fields
	GPIOA->AFR[0] &= ~(0xFUL << 24);
	GPIOA->AFR[0] &= ~(0xFUL << 28);

	//Selects AF2 for TIM3_CH1 and TIM3_CH2
	GPIOA->AFR[0] |= (0x2UL << 24);
	GPIOA->AFR[0] |= (0x2UL << 28);

	//Configure TIM3 for 20 kHz PWM
	//TIM3 input clock = 80 MHz
	TIM3->PSC = 0;
	TIM3->ARR = 3999;

	//Disable both output channels while config.
	TIM3->CCER &= ~(TIM_CCER_CC1E | TIM_CCER_CC2E);

	/*Clears channel selection and PWM mode fields.
	 * CC1S [1:0]: Channel 1 config. as output (00)
	 * OC1M [6:4]: PWM mode 1 (110)
	 * OC1PE [3]: Enable preload (1)
	 * CC2S [9:8]: Channel 2 config as output (00)
	 * OC2M [14:12]: PWM mode 1 (110)
	 * OC2PE [11]: Enable preload (1)
	 */

	TIM3->CCMR1 &= ~(TIM_CCMR1_CC1S | TIM_CCMR1_CC2S | TIM_CCMR1_OC1M
			| TIM_CCMR1_OC2M);

	//Sets Ch.1 and Ch.2  to PWM mode 1
	TIM3->CCMR1 |= (0x6UL << 4);
	TIM3->CCMR1 |= (0x6UL << 12);

	//Enable Preload bits for both channels
	TIM3->CCMR1 |= TIM_CCMR1_OC1PE | TIM_CCMR1_OC2PE;

	//Initially duty cycle is set to 0%
	TIM3->CCR1 = 0;
	TIM3->CCR2 = 0;

	//Active-high PWM polarity for both channels
	TIM3->CCER &= ~(TIM_CCER_CC1P | TIM_CCER_CC2P);

	//Enable ARR preloading
	TIM3->CR1 |= TIM_CR1_ARPE;

	//Load prescaler, period, and duty-cycle settings
	TIM3->EGR = TIM_EGR_UG;

	//Clear the update flag created by UG
	TIM3->SR = ~TIM_SR_UIF;

	//Enable Channel 1 and Channel 2 outputs
	TIM3->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;

	//PB3 and PB4 are right IN1 and IN2. PB10 is left IN1. PB6 is standby.
	GPIOB->MODER &= ~((0x3UL << 6) | (0x3UL << 8) | (0x3UL << 12)
			| (0x3UL << 20));
	GPIOB->MODER |= (0x1UL << 6) | (0x1UL << 8) | (0x1UL << 12) | (0x1UL << 20);

	//PC7 is left IN2
	GPIOC->MODER &= ~(0x3UL << 14);
	GPIOC->MODER |= (0x1UL << 14);

	//PB3, PB4, and PB10 low. PB6 high. PC7 low.
	GPIOB->BSRR = (1UL << (3 + 16)) | (1UL << (4 + 16)) | (1UL << (10 + 16))
			| (1UL << 6);
	GPIOC->BSRR = (1UL << (7 + 16));

	// Start the TIM3 counter
	TIM3->CR1 |= TIM_CR1_CEN;
}

static void side_set(GPIO_TypeDef *in1_port, uint32_t in1,
		GPIO_TypeDef *in2_port, uint32_t in2, int percent,
		volatile uint32_t *ccr) {
	uint32_t duty;

	if (percent > 100) {
		percent = 100;
	}
	if (percent < -100) {
		percent = -100;
	}

	if (percent > 0) {
		in1_port->BSRR = (1UL << in1);
		in2_port->BSRR = (1UL << (in2 + 16));
	} else if (percent < 0) {
		in1_port->BSRR = (1UL << (in1 + 16));
		in2_port->BSRR = (1UL << in2);
		percent = -percent;
	} else {
		in1_port->BSRR = (1UL << (in1 + 16));
		in2_port->BSRR = (1UL << (in2 + 16));
	}

	duty = ((uint32_t) percent * 4000U) / 100U;
	*ccr = duty;
}

void drive_set_speed(int left_percent, int right_percent) {
	side_set(GPIOB, 10, GPIOC, 7, left_percent, &TIM3->CCR2);
	side_set(GPIOB, 3, GPIOB, 4, right_percent, &TIM3->CCR1);
	printf("left %d right %d\r\n", left_percent, right_percent);
}

void drive_stop(void) {
	drive_set_speed(0, 0);
}
