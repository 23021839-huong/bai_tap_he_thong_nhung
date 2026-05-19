#include "stm32f4xx.h"

/* delay */
void delay_ms_main(uint32_t ms)
{
    /* 4000 uoc luong cho 1ms voi clock 16mhz */
    for (uint32_t i = 0; i < ms * 4000; i++)
    {
    }
}

/* gpio */
void GPIO_Config(void)
{
    /* bat clock port a va port b */
    RCC->AHB1ENR |= (1 << 0);
    RCC->AHB1ENR |= (1 << 1);

    /* cau hinh pa5 output */
    GPIOA->MODER &= ~(3 << 10);
    GPIOA->MODER |= (1 << 10);

    /* cau hinh pb7 output */
    GPIOB->MODER &= ~(3 << 14);
    GPIOB->MODER |= (1 << 14);
}

/* timer */
void TIM3_Config_500ms(void)
{
    /* bat clock tim3 */
    RCC->APB1ENR |= (1 << 1);

    /* prescaler */
    /* 16mhz / 16000 = 1000hz */
    TIM3->PSC = 16000 - 1;

    /* arr */
    /* dem 500 lan se tran */
    TIM3->ARR = 500 - 1;

    /* bat update interrupt */
    TIM3->DIER |= (1 << 0);

    /* enable interrupt trong nvic */
    NVIC_EnableIRQ(TIM3_IRQn);

    /* bat timer */
    TIM3->CR1 |= (1 << 0);
}

/* timer interrupt */
void TIM3_IRQHandler(void)
{
    /* kiem tra co update interrupt */
    if (TIM3->SR & (1 << 0))
    {
        /* dao trang thai pa5 */
        GPIOA->ODR ^= (1 << 5);

        /* clear interrupt flag */
        TIM3->SR &= ~(1 << 0);
    }
}

/* main */
int main(void)
{
    /* khoi tao */
    GPIO_Config();
    TIM3_Config_500ms();

    while (1)
    {
        /* nhay led pb7 */
        GPIOB->ODR ^= (1 << 7);

        delay_ms_main(1000);

        /* main dang delay
           nhung timer van chay interrupt */
    }
}
