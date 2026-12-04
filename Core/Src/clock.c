/*
 * clock.c
 *
 *
 */

#include "stm32l476xx.h"

void clock_init_80mhz(void)
{

	//Enable internal 16 MHz oscillator
	RCC->CR |= (1UL << 8);

	//Polling until HSIRDY (bit 10) becomes 1, HSI16 oscillator is stable and ready
	while((RCC->CR & (1UL << 10)) == 0UL)
	{
		//Wait for oscillator to be ready
	}

	//Enables PWR clock
	RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;

	//Voltage Scaling (VOS)
	//Clears VOS bits [10:9] and sets to 1, VOS determines the range
	PWR->CR1 = (PWR->CR1 & ~(0x3UL << 9)) | (1UL << 9);

	//Voltage Scaling Flag (VOSF)
	//Checks the VOSF
	while((PWR->SR2 & (1UL << 10)) != 0UL)
	{
		//Waits for VOSF to clear
	}

	/*Access Control Register (ACR) controls the flash latency.
	 * LATENCY field occupies bits [2:0], for a CPU clock that is going up to 80 MHz
	 * it needs 4 wait states.
	 */
	FLASH->ACR = (FLASH->ACR & ~(0x7UL << 0)) | (0x4UL << 0);

	// Verify that 4 wait states were applied
	while ((FLASH->ACR & 0x7UL) != 0x4UL)
	{
		// Wait for the setting to take effect
	}

	//Clears and sets PLL source to HSI16
    RCC->PLLCFGR &= ~(0x3UL << 0);
    RCC->PLLCFGR |= (0x2UL << 0);

    //Clears PLLM bits [6:4] and configures to divide by 2, 001 divides by 2
    RCC->PLLCFGR &= ~(0x7UL << 4);
    RCC->PLLCFGR |= (1UL << 4);

    //Clear PLLN bits [14:8] and sets PLLN to multiply by 20
    //(16 MHz / 2 ) * 20 = 160 MHz
    RCC->PLLCFGR &= ~(0x7FUL << 8);
    RCC->PLLCFGR |= (0x14UL << 8);

    //Configure PLLR = 2 (binary 00) bits [26:25]
    //160 MHz / 2 = 80MHz
    RCC->PLLCFGR &= ~(0x3UL << 25);

	//Enables PLL R output (PLLREN) bit [24]
    RCC->PLLCFGR |= (1UL << 24);

    //Enables the main PLL (PLLON), bit [24]
    RCC->CR |= (1UL << 24);

    //Polls until PLLRDY is locked and ready
    while((RCC->CR & (1UL << 25)) == 0UL)
    {
    	//Waits for PLLRDY to become 1
    }

    //Configure AHB prescaler (HPRE) to divide by 1
    RCC->CFGR &= ~(0xFUL << 4);

    //Configure APB1 prescaler (PPRE1) to divide by 1
    RCC->CFGR &= ~(0x7UL << 8);

    //Configure APB2 prescaler (PPRE2) to divide by 1
    RCC->CFGR &= ~(0x7UL << 11);

    //Selects PLL as SYSCLK
    //SW occupies bits [1:0]
    RCC->CFGR = (RCC->CFGR & ~(0x3UL << 0)) | (0x3UL << 0);

    //SWS occupies bits [3:2]
    //Waits until SWS confirms PLL is the SYSCLK
    while((RCC->CFGR & (0x3UL << 2)) != (0x3UL << 2))
    {
    	//Wait for the clock switch confirmation
    }







    }
