/*
 * motor.c
 *
 *  Created on: Dec 4, 2026
 *      Author: andre
 */

#define CHANNEL1_DUTY_CYCLE 2000U //25%
#define CHANNEL2_DUTY_CYCLE 2000U //50%

#include "stm32l476xx.h"

void motor_init(void)
{
	//Enable GPIOA clock and TIM3 clock
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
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

    TIM3->CCMR1 &= ~(TIM_CCMR1_CC1S |TIM_CCMR1_CC2S |TIM_CCMR1_OC1M |TIM_CCMR1_OC2M);

    //Sets Ch.1 and Ch.2  to PWM mode 1
    TIM3->CCMR1 |= (0x6UL << 4);
    TIM3->CCMR1 |= (0x6UL << 12);

    //Enable Preload bits for both channels
    TIM3->CCMR1 |= TIM_CCMR1_OC1PE |TIM_CCMR1_OC2PE;

    //Initially duty cycle is set to 0%
    TIM3->CCR1 = CHANNEL1_DUTY_CYCLE;
    TIM3->CCR2 = CHANNEL2_DUTY_CYCLE;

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

    // Start the TIM3 counter
    TIM3->CR1 |= TIM_CR1_CEN;
}
