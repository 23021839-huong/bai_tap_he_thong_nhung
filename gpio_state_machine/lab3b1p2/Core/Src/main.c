#include "stm32f4xx.h"

void delay_ms(uint32_t ms);
uint8_t read_button(uint8_t pin);

int main(void)
{
    /* Enable clock */
    RCC->AHB1ENR |= (1 << 0);
    RCC->AHB1ENR |= (1 << 2);

    /* PB0 - OUTPUT (LED) */
    GPIOB->MODER &= ~(3 << (0 * 2));
    GPIOB->MODER |=  (1 << (0 * 2));

    /* PA0, PA1 - INPUT (BUTTON) */
    GPIOA->MODER &= ~(3 << (0 * 2));
    GPIOA->MODER &= ~(3 << (1 * 2));

    while (1)
    {
        uint8_t sw1 = read_button(0); // PA0
        uint8_t sw2 = read_button(1); // PA1

        if (sw1 && sw2)
            GPIOB->BSRR = (1 << 0);        // LED ON
        else
            GPIOB->BSRR = (1 << (0 + 16)); // LED OFF
    }
}/* ============ Debounce giống phần 1 ============ */
uint8_t read_button(uint8_t pin)
{
    if ((GPIOA->IDR & (1 << pin)) == 0) // nghi ngờ nhấn
    {
        delay_ms(20);

        if ((GPIOA->IDR & (1 << pin)) == 0) // xác nhận
        {
            return 1;
        }
    }
    return 0;
}/* ============ Delay ============ */
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (volatile uint32_t j = 0; j < 4000; j++);
}
