#include "stm32f4xx.h"

/* ================= GLOBAL ================= */
volatile uint8_t state = 0; // 0: LED1, 1: LED2, 2: LED3

/* ================= PROTOTYPE ================= */
void GPIO_Init_Custom(void);
void EXTI_Init_Custom(void);
void update_led(void);

/* ================= MAIN ================= */
int main(void)
{
    GPIO_Init_Custom();
    EXTI_Init_Custom();

    // Ban đầu LED1 sáng
    update_led();

    while (1)
    {
        // Không xử lý logic ở đây theo đề
    }
}/* ================= GPIO ================= */
void GPIO_Init_Custom(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    /* PA5, PA6, PA7: OUTPUT */
    GPIOA->MODER &= ~((3 << (5*2)) | (3 << (6*2)) | (3 << (7*2))); //and
    GPIOA->MODER |=  ((1 << (5*2)) | (1 << (6*2)) | (1 << (7*2))); //

    /* SW1: PC8 */
    GPIOC->MODER &= ~(3 << (8 * 2));

    /* SW2: PC9 */
    GPIOC->MODER &= ~(3 << (9 * 2));

}/* ================= EXTI ================= */
void EXTI_Init_Custom(void)
{
    RCC->APB2ENR |= (1 << 14); // cap xung cl cho syssfg

    /* Map PC8 → EXTI8 */
    SYSCFG->EXTICR[2] &= ~(0xF << 0);
    SYSCFG->EXTICR[2] |=  (0x2 << 0);

    /* Map PC9 → EXTI9 */
    SYSCFG->EXTICR[2] &= ~(0xF << 4);
    SYSCFG->EXTICR[2] |=  (0x2 << 4);

    /* Unmask */
    EXTI->IMR |= (1 << 8) | (1 << 9); // cho phep tao ngat

    /* Falling edge */
    EXTI->FTSR |= (1 << 8) | (1 << 9);
    EXTI->RTSR &= ~((1 << 8) | (1 << 9));

    /* Clear pending */
    EXTI->PR |= (1 << 8) | (1 << 9);

    /* Enable IRQ */
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}/* ================= UPDATE LED ================= */
void update_led(void)
{
    /* Tắt toàn bộ LED */
    GPIOA->BSRR = (1 << (5 + 16)) |
                  (1 << (6 + 16)) |
                  (1 << (7 + 16));

    /* Bật LED theo state */
    GPIOA->BSRR = (1 << (5 + state));
}/* ================= ISR ================= */
void EXTI9_5_IRQHandler(void)
{
    /* SW1: PC8 (dịch trái) */
    if (EXTI->PR & (1 << 8)) // nut nao nhan
    {
        EXTI->PR |= (1 << 8);
        if (state == 2)
                   state = 0;
               else
                   state++;
        update_led();
    }

    /* SW2: PC9 (dịch phải) */
    if (EXTI->PR & (1 << 9))
    {
        EXTI->PR |= (1 << 9);

        if (state == 0)
            state = 2;
        else
            state--;

        update_led();
    }
}
