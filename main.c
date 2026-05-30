#define STM32F103xB
#include "stm32f1xx.h"

int main(void) {

	//GPIOA and GPIOB and GPIOC activated
	RCC->APB2ENR |= (0x7 << 2);

	//TIM2 Enable
	RCC->APB1ENR |= (0x1 << 0);

	//PC13 is used as output
	GPIOC->CRH &= ~(0xF << 20);
	GPIOC->CRH |= (0x3 << 20);
	GPIOC->ODR |= (1 << 13);

	//PB8 for switch input
	GPIOB->CRH &= ~(0xF << 0);
	GPIOB->CRH |= (0x8 << 0);
	GPIOB->ODR &= ~(1 << 8);

	//PB5 PB6 PB7 for RGB LED
	GPIOB->CRL &= ~(0xFFF << 20);
	GPIOB->CRL |= (0x3 << 20);
	GPIOB->CRL |= (0x3 << 24);
	GPIOB->CRL |= (0x3 << 28);
	GPIOB->ODR |= ( (1 << 5) | (1 << 6) | (1 << 7) );

	//PA0 and PA1 for Input(Pull-Ups)
	GPIOA->CRL &= ~(0xFF << 0);
	GPIOA->CRL |= (0x8 << 0);
	GPIOA->CRL |= (0x8 << 4);
	GPIOA->ODR |= ( (1 << 0) | (1 << 1));

	//Setup TIM2
	TIM2->CCMR1 |= ((1 << 0) | (1 << 8)); //map channel 1 and channel 2 to TI1 and TI2
	TIM2->SMCR |= (3 << 0); //Encoder mode 3 (watch both Channel 1 and Channel 2)
	TIM2->CR1 |= (1 << 0);


	volatile int btn_pressed = 0;
	volatile int btn_press_cnf = 0;
	volatile int btn_rel_cnf = 0;

	const int thresLvl = 2000;

	//LED color number
	volatile int col = 0;
	volatile int led_on = 0;

	while(1){

		col = TIM2->CNT / 4;

		if(GPIOB->IDR & (1 << 8)) {

			if(btn_pressed == 0) {
				btn_press_cnf++;
				btn_rel_cnf = 0;

				if(btn_press_cnf > thresLvl) {
					GPIOC->ODR ^= (1 << 13);
					led_on ^= 1;
					btn_pressed = 1;
				}
			}
		}
		else {

			if(btn_pressed == 1) {
				btn_rel_cnf++;
				btn_press_cnf = 0;

				if(btn_rel_cnf > thresLvl) {

					btn_pressed = 0;
				}
			}
		}

		//LED All Turn OFF
		GPIOB->ODR |= ( (1 << 5) | (1 << 6) | (1 << 7) );


		if(led_on) {
			switch(col % 3) {
			case 0:
				GPIOB->ODR &= ~(1 << 5);
				break;
			case 1:
				GPIOB->ODR &= ~(1 << 6);
				break;
			case 2:
				GPIOB->ODR &= ~(1 << 7);
				break;
			}
		}

	}
}
