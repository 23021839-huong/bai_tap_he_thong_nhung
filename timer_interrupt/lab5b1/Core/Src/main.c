#include "stm32f4xx.h"

void delay_1s(void);

/* ================= MAIN ================= */
int main(void)
{
    /* Enable clock GPIOA */
	RCC->AHB1ENR |= (1 << 0);

    /* PA5 - OUTPUT (LED) */
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));

    /* Enable clock TIM2 */
    RCC->APB1ENR |= (1 << 0);

    /* Timer config */
    TIM2->PSC = 15999;        // 1ms
    TIM2->ARR = 999;          // 1s

    TIM2->CR1 &= ~(1 << 4);   // DIR = 0 (Upcounter)
    TIM2->CR1 |=  (1 << 0);   // Enable timer

    while (1)
    {
        /* LED ON */
        GPIOA->BSRR = (1 << 5);

        delay_1s();

        /* LED OFF */
        GPIOA->BSRR = (1 << (5 + 16));

        delay_1s();
    }
}

/* ================= DELAY ================= */
void delay_1s(void)
{
    TIM2->CNT = 0;

    TIM2->SR &= ~(1 << 0);           // Clear UIF
    while ((TIM2->SR & (1 << 0)) == 0);

    TIM2->SR &= ~(1 << 0);           // Clear again
}

