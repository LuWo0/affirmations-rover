#include "audio.h"
#include "main.h"

static uint32_t play_ms;
static uint8_t play_armed;

void audio_init(void) {
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN;
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	GPIOB->MODER &= ~GPIO_MODER_MODE5;

	GPIOA->MODER = (GPIOA->MODER & ~GPIO_MODER_MODE9)
			| (2 << GPIO_MODER_MODE9_Pos);
	GPIOA->AFR[1] = (GPIOA->AFR[1] & ~(0xF << 4)) | (7 << 4);

	USART1->BRR = 80000000 / 9600;
	USART1->CR1 |= USART_CR1_TE | USART_CR1_UE;
	GPIOB->PUPDR = (GPIOB->PUPDR & ~GPIO_PUPDR_PUPD5) | GPIO_PUPDR_PUPD5_0;
}

void audio_play_track(uint16_t track) {
	uint16_t sum = (uint16_t) (0xFF + 0x06 + 0x12 + (track >> 8)
			+ (track & 0xFF));
	uint16_t checksum = (uint16_t) (0 - sum);
	uint8_t frame[10];

	frame[0] = 0x7E;
	frame[1] = 0xFF;
	frame[2] = 0x06;
	frame[3] = 0x12;
	frame[4] = 0x00;
	frame[5] = (uint8_t) (track >> 8);
	frame[6] = (uint8_t) track;
	frame[7] = (uint8_t) (checksum >> 8);
	frame[8] = (uint8_t) checksum;
	frame[9] = 0xEF;

	for (int i = 0; i < 10; i++) {
		printf("%02X ", frame[i]);
		while ((USART1->ISR & USART_ISR_TXE) == 0)
			;
		USART1->TDR = frame[i];
	}
	play_ms = HAL_GetTick();
	play_armed = 1;
	printf("\r\n");

}

int audio_is_busy(void) {
	if ((GPIOB->IDR & (1 << 5)) == 0) {
		return 1;
	}
	if (play_armed && (HAL_GetTick() - play_ms) < 3000) {
		return 1;
	}
	return 0;
}
