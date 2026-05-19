#include "stm32f401xe.h"

/* GLOBAL */
volatile uint32_t t1 = 0, t2 = 0;
volatile uint32_t duration = 0;
volatile float distance = 0;
volatile uint8_t capture_flag = 0;

/* ================= GPIO INIT ================= */
void GPIO_Init(){
	RCC->AHB1ENR |= (1<<0); // GPIOA

	// PA1 = TRIG (output)
	GPIOA->MODER &= ~(3<<2);
	GPIOA->MODER |=  (1<<2);

	// PA0 = TIM2_CH1 (AF1)
	GPIOA->MODER &= ~(3<<0);
	GPIOA->MODER |=  (2<<0);

	GPIOA->AFR[0] &= ~(0xF << 0);
	GPIOA->AFR[0] |=  (1 << 0); // AF1
}

/* ================= TIM2 INPUT CAPTURE ================= */
void TIM2_Init(){
	RCC->APB1ENR |= (1<<0); // TIM2

	TIM2->PSC = 16 - 1;        // 16MHz → 1MHz (1us)
	TIM2->ARR = 0xFFFFFFFF;

	TIM2->CCMR1 |= (1<<0);    // CC1 input

	TIM2->CCER &= ~(1<<1);    // rising edge
	TIM2->CCER |= (1<<0);     // enable capture

	TIM2->DIER |= (1<<1);     // interrupt CC1

	NVIC_EnableIRQ(TIM2_IRQn);

	TIM2->CR1 |= (1<<0);      // start
}

/* ================= TIM3 DELAY ================= */
void TIM3_Init(){
	RCC->APB1ENR |= (1<<1); // TIM3

	TIM3->PSC = 16 - 1;   // 1MHz (1us)
	TIM3->ARR = 0xFFFF;

	TIM3->CR1 |= (1<<0);
}

void delay_us(uint16_t us){
	TIM3->CNT = 0;
	while(TIM3->CNT < us);
}

/* ================= TRIGGER ================= */
void HCSR04_Trigger(){
	capture_flag = 0;

	GPIOA->ODR &= ~(1<<1);
	delay_us(2);

	GPIOA->ODR |= (1<<1);
	delay_us(10);

	GPIOA->ODR &= ~(1<<1);
}

/* ================= INTERRUPT ================= */
void TIM2_IRQHandler(){
	if (TIM2->SR & (1<<1)) // CC1IF
	{
		if (capture_flag == 0)
		{
			t1 = TIM2->CCR1;
			capture_flag = 1;

			// switch to falling edge
			TIM2->CCER |= (1<<1);
		}
		else
		{
			t2 = TIM2->CCR1;

			if (t2 >= t1)
				duration = t2 - t1;
			else
				duration = (0xFFFFFFFF - t1 + t2);

			// lọc nhiễu
			if (duration > 100 && duration < 30000)
			{
				distance = duration / 2.0f / 29.412f;
			}

			capture_flag = 0;

			// back to rising edge
			TIM2->CCER &= ~(1<<1);
		}

		TIM2->SR &= ~(1<<1);
	}
}

/* ================= MAIN ================= */
int main(){
	GPIO_Init();
	TIM2_Init();
	TIM3_Init();

	// bỏ vài lần đo đầu để ổn định
	for(int i = 0; i < 5; i++){
		HCSR04_Trigger();
		for(int j = 0; j < 600000; j++);
	}

	while(1)
	{
		HCSR04_Trigger();

		// delay ~60ms giữa các lần đo
		for(int i = 0; i < 600000; i++);
	}
}

