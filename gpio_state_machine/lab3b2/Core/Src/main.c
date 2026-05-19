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

    /* PB0, PB1, PB2 output */
    GPIOB->MODER &= ~(0x3F << (0 * 2));
    GPIOB->MODER |=  (0x15 << (0 * 2)); // 01 01 01

    /* PA0 input */
    GPIOA->MODER &= ~(3 << (0 * 2));

    uint8_t counter = 0;

    while (1)
    {
        // nhấn nút
        if ((GPIOA->IDR & (1 << 0)) == 0)
        {
            delay_ms(20); // debounce

            if ((GPIOA->IDR & (1 << 0)) == 0)
            {
                // tăng counter
                counter++;
                if (counter > 7)
                    counter = 0;

                /* ===== xuất ra LED bằng BSRR ===== */

                // tắt PB0, PB1, PB2
                GPIOB->BSRR = (1 << (0 + 16)) |
                              (1 << (1 + 16)) |
                              (1 << (2 + 16));

                // bật theo giá trị counter
                if (counter & (1 << 0)) GPIOB->BSRR = (1 << 0);
                if (counter & (1 << 1)) GPIOB->BSRR = (1 << 1);
                if (counter & (1 << 2)) GPIOB->BSRR = (1 << 2);

                // chờ nhả nút
                while ((GPIOA->IDR & (1 << 0)) == 0);

                delay_ms(20);
            }
        }
    }
}
