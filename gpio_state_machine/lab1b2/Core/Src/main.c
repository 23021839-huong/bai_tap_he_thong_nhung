#include "stm32f4xx_hal.h"

#define button_pressed 0

void init_led(void)
{
    // 1. Enable clock for GPIOA
    RCC->AHB1ENR |= (1 << 0);

    // 2. PA5 output mode
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));
}

void init_button(void)
{
    // 4. Enable clock for GPIOC
    RCC->AHB1ENR |= (1 << 2);

    // 5. PC13 input mode
    GPIOC->MODER &= ~(3 << (13 * 2));
    // (mặc định đã là input nên không cần set lại)
}

int main(void)
{
    init_led();
    init_button();

    uint32_t read_status;

    while (1)
    {
        // 6. Read button status
        read_status = GPIOC->IDR & (1 << 13);

        if (read_status == button_pressed)
        {
            // 7. Button pressed → LED ON
            GPIOA->BSRR = (1 << 5);
        }
        else
        {
            // Button not pressed → LED OFF
            GPIOA->BSRR = (1 << (5 + 16));
        }
    }
}
