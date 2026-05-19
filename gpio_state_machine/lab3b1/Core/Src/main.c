#include "stm32f4xx.h"

void delay_ms(uint32_t ms);

int main(void)
{
    /* Enable clock */
    RCC->AHB1ENR |= (1 << 0); // LED
    RCC->AHB1ENR |= (1 << 2); // Button

    /* PA5 - OUTPUT (LED) */
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));

    /* PC13 - INPUT (BUTTON USER) */
    GPIOC->MODER &= ~(3 << (13 * 2));
    // Không cần pull-up vì board đã có sẵn

    uint8_t led_state = 0;

    while (1)
    {
        // Nút USER: nhấn = 0
        if ((GPIOC->IDR & (1 << 13)) == 0)
        {
            delay_ms(20); // debounce

            if ((GPIOC->IDR & (1 << 13)) == 0)
            {
                // Toggle LED
                led_state = !led_state;

                if (led_state)
                    GPIOA->ODR |= (1 << 5);   // bật LED
                else
                    GPIOA->ODR &= ~(1 << 5);  // tắt LED

                // Chờ nhả nút
                while ((GPIOC->IDR & (1 << 13)) == 0);

                delay_ms(20); // debounce release
            }
        }
    }
}

/* Delay đơn giản */
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 4000; j++);
}
