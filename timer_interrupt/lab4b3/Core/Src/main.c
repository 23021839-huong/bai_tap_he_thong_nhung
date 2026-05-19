#include "stm32f4xx.h"


void gpio_init_custom(void);
void exti_init_custom(void);
void delay_ms(uint32_t ms);

int main(void)
{
    gpio_init_custom();
    exti_init_custom();

    while (1)
    {

    }
}

/* gpio */
void gpio_init_custom(void)
{
    RCC->AHB1ENR |= (1 << 0);
    RCC->AHB1ENR |= (1 << 2);

    /* output led pa5 pa6 pa7 */

    GPIOA->MODER &= ~(0x3F << (5 * 2));
    GPIOA->MODER |= (0x15 << (5 * 2));

    /* input sw1 pc0 */
    GPIOC->MODER &= ~(3 << (0 * 2));

    /* input sw2 pc1 */
    GPIOC->MODER &= ~(3 << (1 * 2));

    /* input sw3 pc2 */
    GPIOC->MODER &= ~(3 << (2 * 2));
}

/* exti */
void exti_init_custom(void)
{
    /* cap xung clk cho syscfg */
    RCC->APB2ENR |= (1 << 14);

    /* map pc0 pc1 pc2 */
    SYSCFG->EXTICR[0] &= ~(0xFFF);

    SYSCFG->EXTICR[0] |=
        (0x2 << 0) |
        (0x2 << 4) |
        (0x2 << 8);

    /* unmask */
    EXTI->IMR |=
        (1 << 0) |
        (1 << 1) |
        (1 << 2);

    /* falling edge */
    EXTI->FTSR |=
        (1 << 0) |
        (1 << 1) |
        (1 << 2);

    /* clear pending */
    EXTI->PR |=
        (1 << 0) |
        (1 << 1) |
        (1 << 2);

    /* priority */
    NVIC_SetPriority(EXTI0_IRQn, 2);
    NVIC_SetPriority(EXTI1_IRQn, 1);
    NVIC_SetPriority(EXTI2_IRQn, 0);

    /* bat ngat trong nvic */
    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI2_IRQn);
}

/* isr */

/* sw1 led1 nhap nhay cham */
void EXTI0_IRQHandler(void)
{
    /* kiem tra xem pc0 co tao ngat khong */
    if (EXTI->PR & (1 << 0))
    {
        /* clear pending */
        EXTI->PR |= (1 << 0);

        for (int i = 0; i < 5; i++)
        {
            /* on */
            GPIOA->BSRR = (1 << 5);

            delay_ms(500);

            /* off */
            GPIOA->BSRR = (1 << (5 + 16));

            delay_ms(500);
        }
    }
}

/* sw2 led2 nhap nhay nhanh */
void EXTI1_IRQHandler(void)
{
    if (EXTI->PR & (1 << 1))
    {
        EXTI->PR |= (1 << 1);

        for (int i = 0; i < 10; i++)
        {
            /* on */
            GPIOA->BSRR = (1 << 6);

            delay_ms(100);

            /* off */
            GPIOA->BSRR = (1 << (6 + 16));

            delay_ms(100);
        }
    }
}

/* sw3 led3 sang 3 giay */
void EXTI2_IRQHandler(void)
{
    if (EXTI->PR & (1 << 2))
    {
        EXTI->PR |= (1 << 2);

        /* on */
        GPIOA->BSRR = (1 << 7);

        delay_ms(3000);

        /* off */
        GPIOA->BSRR = (1 << (7 + 16));
    }
}

/* delay */
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
    {
        for (volatile uint32_t j = 0; j < 4000; j++);
    }
}
