#include "stm32f4xx.h"

void USART2_Init(void) {
   // step 1: enable clocks
   RCC->AHB1ENR |= (1 << 0);   // enable gpioa clock
   RCC->APB1ENR |= (1 << 17);  // enable usart2 clock

   // step 2: configure pa2 (tx) as alternate function
   GPIOA->MODER &= ~(3 << (2 * 2));
   GPIOA->MODER |=  (2 << (2 * 2)); // af mode

   GPIOA->AFR[0] &= ~(0xF << (4 * 2));
   GPIOA->AFR[0] |=  (7 << (4 * 2)); // af7 = usart2_tx

   // step 3: configure usart2
   USART2->BRR = 0x0683; // 9600 baud (16mhz)

   USART2->CR1 |= (1 << 3); // te: transmitter enable
   USART2->CR1 |= (1 << 13); // ue: usart enable
}

void USART2_SendChar(char c) {
   while (!(USART2->SR & (1 << 7))); // wait txe
   USART2->DR = c; // send data
}

void USART2_SendString(const char *str) {
   while (*str) {
       USART2_SendChar(*str++);
   }
}

int main(void) {
   USART2_Init(); // initialize usart2

   USART2_SendString("Hello from STM32!\r\n"); // send string

   while (1);
}
