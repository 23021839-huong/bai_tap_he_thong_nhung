#include "stm32f4xx.h"

/* ================== DELAY ================== */
void delay_ms(int time)
{
    for (int i = 0; i < time * 4000; i++);
}

/* ================== INIT LED (PA5) ================== */
void init_led()
{
    RCC->AHB1ENR |= (1 << 0);   // Enable GPIOA

    GPIOA->MODER &= ~(3 << 10);
    GPIOA->MODER |=  (1 << 10); // PA5 output

    GPIOA->OTYPER &= ~(1 << 5); // Push-pull
    GPIOA->PUPDR  &= ~(3 << 10); // No pull
}

/* ================== INIT BUTTON (PC13, PC8) ================== */
void init_button()
{
    RCC->AHB1ENR |= (1 << 2);   // Enable GPIOC

    // PC13 input (user button - có pull-up ngoài)
    GPIOC->MODER &= ~(3 << 26);
    GPIOC->PUPDR &= ~(3 << 26);

    // PC8 input (dùng pull-up nội)
    GPIOC->MODER &= ~(3 << 16);
    GPIOC->PUPDR &= ~(3 << 16);
    GPIOC->PUPDR |=  (1 << 16); // Pull-up
}

/* ================== INIT EXTI ================== */
void init_interrupt()
{
    RCC->APB2ENR |= (1 << 14);  // Enable SYSCFG

    // Map PC13 → EXTI13
    SYSCFG->EXTICR[3] &= ~(0xF << 4);
    SYSCFG->EXTICR[3] |=  (0x2 << 4);

    // Map PC8 → EXTI8
    SYSCFG->EXTICR[2] &= ~(0xF << 0);
    SYSCFG->EXTICR[2] |=  (0x2 << 0);

    // Unmask interrupt
    EXTI->IMR |= (1 << 13) | (1 << 8);

    // Falling edge trigger
    EXTI->FTSR |= (1 << 13) | (1 << 8);
    EXTI->RTSR &= ~((1 << 13) | (1 << 8));

    // Clear pending
    EXTI->PR |= (1 << 13) | (1 << 8);

    // Priority
    NVIC_SetPriority(EXTI15_10_IRQn, 1);
    NVIC_SetPriority(EXTI9_5_IRQn, 2);

    // Enable IRQ
    NVIC_EnableIRQ(EXTI15_10_IRQn);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}

/* ================== ISR: PC13 ================== */
void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & (1 << 13))
    {
        EXTI->PR |= (1 << 13);

        GPIOA->BSRR = (1 << 5);   // LED ON
        delay_ms(3000);
    }
}

/* ================== ISR: PC8 ================== */
void EXTI9_5_IRQHandler(void)
{
    if (EXTI->PR & (1 << 8))
    {
        EXTI->PR |= (1 << 8);

        GPIOA->BSRR = (1 << (5 + 16)); // LED OFF
        delay_ms(3000);
    }
}

/* ================== MAIN ================== */
int main()
{
    init_led();
    init_button();
    init_interrupt();

    while (1)
    {
        GPIOA->BSRR = (1 << 5);        // ON
        delay_ms(100);

        GPIOA->BSRR = (1 << (5 + 16)); // OFF
        delay_ms(100);
    }
}
