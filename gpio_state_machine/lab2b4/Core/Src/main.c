#include "stm32f4xx_hal.h"

#define button_pressed 0

#define button1 11
#define button2 12
#define button3 13

void init_led(void)
{
    // 1. Enable clock for GPIOA
    RCC->AHB1ENR |= (1 << 0);

    // PA5, PA6, PA7 as output
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));

    GPIOA->MODER &= ~(3 << (6 * 2));
    GPIOA->MODER |=  (1 << (6 * 2));

    GPIOA->MODER &= ~(3 << (7 * 2));
    GPIOA->MODER |=  (1 << (7 * 2));
}

void init_button(void)
{
    // Enable clock for GPIOC
    RCC->AHB1ENR |= (1 << 2);

    // PC11, PC12, PC13 as input
    GPIOC->MODER &= ~(3 << (11 * 2));
    GPIOC->MODER &= ~(3 << (12 * 2));
    GPIOC->MODER &= ~(3 << (13 * 2));

    // Không cần pull-up nội vì đã pull-up bằng trở ngoài
}

int main(void)
{
    init_led();
    init_button();

    uint32_t read_button1;
    uint32_t read_button2;
    uint32_t read_button3;

    while (1)
    {
        read_button1 = (GPIOC->IDR >> button1) & 0x1;
        read_button2 = (GPIOC->IDR >> button2) & 0x1;
        read_button3 = (GPIOC->IDR >> button3) & 0x1;

        // Button1 → LED PA5
        if (read_button1 == button_pressed)
            GPIOA->BSRR = (1 << 5);
        else
            GPIOA->BSRR = (1 << (5 + 16));

        // Button2 → LED PA6
        if (read_button2 == button_pressed)
            GPIOA->BSRR = (1 << 6);
        else
            GPIOA->BSRR = (1 << (6 + 16));

        // Button3 → LED PA7
        if (read_button3 == button_pressed)
            GPIOA->BSRR = (1 << 7);
        else
            GPIOA->BSRR = (1 << (7 + 16));
    }
}
