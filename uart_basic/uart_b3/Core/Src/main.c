#include "stm32f4xx.h"
volatile int mode = 0;
void delay(volatile int t) {
   for(int i = 0; i < t; i++);
}
void USART2_Init(void) {
   RCC->AHB1ENR |= (1 << 0);   // GPIOA
   RCC->APB1ENR |= (1 << 17);  // USART2
   GPIOA->MODER |= (2 << (2 * 2)); // PA2 AF
   GPIOA->AFR[0] |= (7 << (4 * 2)); // AF7
   USART2->BRR = 0x0683; // 9600
   USART2->CR1 |= (1 << 3); // TE
   USART2->CR1 |= (1 << 13); // UE
}
void USART2_SendChar(char c) {
   while (!(USART2->SR & (1 << 7)));
   USART2->DR = c;
}
void USART2_SendString(char *s) {
   while (*s) USART2_SendChar(*s++);
}
void GPIO_Init(void) {
   RCC->AHB1ENR |= (1 << 1) | (1 << 2); // GPIOB, GPIOC
   // PB0 output (LED)
   GPIOB->MODER |= (1 << (2 * 0));
   // PC1 input (button)
   GPIOC->MODER &= ~(3 << (2 * 1));
}
int button_pressed(void) {
   return !(GPIOC->IDR & (1 << 1)); // active low
}
void send_mode(void) {
   if (mode == 0) USART2_SendString("MODE 0: LED OFF\r\n");
   if (mode == 1) USART2_SendString("MODE 1: LED ON\r\n");
   if (mode == 2) USART2_SendString("MODE 2: SLOW BLINK\r\n");
   if (mode == 3) USART2_SendString("MODE 3: FAST BLINK\r\n");
}
int main(void) {
   GPIO_Init();
   USART2_Init();
   int last = 0;
   while (1) {
       int now = button_pressed();
       if (last == 0 && now == 1) { // nhấn
           mode++;
           if (mode > 3) mode = 0;
           send_mode();
       }
       last = now;
       // điều khiển LED
       if (mode == 0) GPIOB->ODR &= ~(1 << 0);
       if (mode == 1) GPIOB->ODR |= (1 << 0);
       if (mode == 2) {
           GPIOB->ODR ^= (1 << 0);
           delay(800000);
       }
       if (mode == 3) {
           GPIOB->ODR ^= (1 << 0);
           delay(150000);
       }
   }
}

