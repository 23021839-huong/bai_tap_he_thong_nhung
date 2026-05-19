#include "stm32f4xx.h"

/* delay */
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 4000; j++);
}

int main(void)
{
    /* Enable clock */
    RCC->AHB1ENR |= (1 << 0);
    RCC->AHB1ENR |= (1 << 1);

    /* PB0 output (LED) */
    GPIOB->MODER &= ~(3 << (0 * 2));
    GPIOB->MODER |=  (1 << (0 * 2));

    /* PA0 input + pull-up */
    GPIOA->MODER &= ~(3 << (0 * 2));
    // trở
    GPIOA->PUPDR &= ~(3 << (0 * 2));
    GPIOA->PUPDR |=  (1 << (0 * 2));

    uint8_t counter = 0;

    while (1)
    {
        // phát hiện nhấn
        if ((GPIOA->IDR & (1 << 0)) == 0)
        {
            delay_ms(20); // debounce

            if ((GPIOA->IDR & (1 << 0)) == 0)
            {
                // tăng bộ đếm (1 → 5)
                counter++;
                if (counter > 5)
                    counter = 1;

                // nhấp nháy LED counter lần
                for (int i = 0; i < counter; i++)
                {
                    GPIOB->BSRR = (1 << 0);        // ON
                    delay_ms(200);

                    GPIOB->BSRR = (1 << (0 + 16)); // OFF
                    delay_ms(200);
                }

                // chờ nhả nút
                while ((GPIOA->IDR & (1 << 0)) == 0);

                delay_ms(20);
            }
        }
    }
}
