#include "stm32f4xx.h"

// --- 1. cau hinh uart2 (9600 baudrate) ---
void UART2_Init(void) {
   RCC->AHB1ENR |= (1 << 0);
   RCC->APB1ENR |= (1 << 17);

   GPIOA->MODER &= ~(3 << (2 * 2));
   GPIOA->MODER |=  (2 << (2 * 2));

   GPIOA->AFR[0] |= (7 << (2 * 4));

   // brr = 16mhz / 9600 = 104.1875 => 104 va 3
   USART2->BRR = (104 << 4) | 3;

   USART2->CR1 |= USART_CR1_TE | USART_CR1_UE;
}

void UART2_SendString(char *str) {
   while (*str) {
       while (!(USART2->SR & USART_SR_TXE));
       USART2->DR = (*str++ & 0xFF);
   }
}

// --- 2. cau hinh ngat ngoai exti cho chan pc1 ---
void EXTI1_PC1_Init(void) {

   // a. cap xung cho gpioc va bo syscfg (de quan ly ngat ngoai)
   RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
   RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

   // b. cau hinh pc1 la input, pull-up
   GPIOC->MODER &= ~(3 << (1 * 2));

   // thanh ghi exticr[0] (tuong duong exticr1) quan ly line 0, 1, 2, 3
   // line 1 nam o bits [7:4]. gia tri 0010 dai dien cho port c.
   SYSCFG->EXTICR[0] &= ~(0xF << 4);
   SYSCFG->EXTICR[0] |=  (0x2 << 4);

   // d. cau hinh mask (cho phep ngat tren line 1)
   EXTI->IMR |= (1 << 1);

   // e. cau hinh trigger (kich hoat khi suon xuong - falling edge)
   // vi cam bien xuat 0 khi co vat, suon xuong la luc vat bat dau xuat hien
   EXTI->FTSR |= (1 << 1);
   EXTI->RTSR &= ~(1 << 1); // khong dung suon len

   // f. kich hoat ngat trong he thong nvic
   NVIC_EnableIRQ(EXTI1_IRQn);
   NVIC_SetPriority(EXTI1_IRQn, 0); // uu tien cao nhat
}

// --- 3. ham xu ly ngat exti1 ---
void EXTI1_IRQHandler(void) {

   // kiem tra xem co dung la line 1 gay ra ngat khong
   if (EXTI->PR & (1 << 1)) {

       // gui thong bao ngay lap tuc
       UART2_SendString("--> Co vat can\r\n");

       // xoa co ngat (ghi 1 vao pr de xoa)
       EXTI->PR |= (1U << 1);
   }
}

void delay_ms(uint32_t ms) {
   uint32_t count = ms * 3000;

   while(count--) __NOP();
}

// --- 4. chuong trinh chinh ---
int main(void) {

   UART2_Init();
   EXTI1_PC1_Init();

   UART2_SendString("He thong san sang...\r\n");

   while (1) {

       // kiem tra pc1 o che do polling trong vong lap
       // neu pc1 == 1 (khong co vat can)
       if (GPIOC->IDR & (1 << 1)) {

           UART2_SendString("Khong co vat\r\n");

           delay_ms(1000); // gui lien tuc moi 500ms
       }

       // khi co vat can (pc1 roi xuong 0), ngat exti1 se tu dong nhay vao
       // exti1_irqhandler, khong can viet code xu ly "co vat" o day.
   }
}
