#include "stm32f401xe.h"

// 1. Khai báo kiểu dữ liệu và Biến toàn cục
typedef enum { GREEN = 0, YELLOW = 1, RED = 2 } TrafficState;

volatile TrafficState state = GREEN;
volatile int timer = 5;
volatile int flag = 0;

// 2. Hàm điều khiển LED vật lý
void Led_Control(TrafficState s) {
    GPIOA->ODR &= ~((1 << 5) | (1 << 6) | (1 << 7)); // Tắt PA5, 6, 7
    if (s == GREEN)  GPIOA->ODR |= (1 << 7); // Xanh - PA7
    if (s == YELLOW) GPIOA->ODR |= (1 << 6); // Vàng - PA6
    if (s == RED)    GPIOA->ODR |= (1 << 5); // Đỏ   - PA5
}

void GPIO_init() {
    // Clock Port A (LED) và Port C (Button)
    RCC->AHB1ENR |= (1 << 0) | (1 << 2);

    // Config PA5, 6, 7 là Output
    GPIOA->MODER &= ~((3 << 10) | (3 << 12) | (3 << 14));
    GPIOA->MODER |=  ((1 << 10) | (1 << 12) | (1 << 14));

    // Config PC13 là Input
    GPIOC->MODER &= ~(3 << 26);

    // Cấu hình Ngắt ngoài EXTI13 cho PC13
    RCC->APB2ENR |= (1 << 14); // Bật SYSCFG clock
    SYSCFG->EXTICR[3] &= ~(0xF << 4); // Clear bits cho EXTI13
    SYSCFG->EXTICR[3] |=  (0x2 << 4); // Chọn Port C cho EXTI13

    EXTI->IMR  |= (1 << 13); // Unmask
    EXTI->FTSR |= (1 << 13); // Cạnh xuống (nhấn nút)

    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void Timer3_Init_up() {
    RCC->APB1ENR |= (1 << 1);        // Bật clock TIM3 (Bit 1)
    TIM3->PSC = 16000 - 1;           // 16MHz / 16000 = 1kHz (1ms mỗi bước)
    TIM3->ARR = 1000 - 1;            // 1000ms = 1s ngắt một lần
    TIM3->DIER |= (1 << 0);          // Cho phép ngắt Update

    NVIC_EnableIRQ(TIM3_IRQn);
    TIM3->CR1 |= (1 << 0);           // CEN = 1
}

// 3. Xử lý Ngắt Nút nhấn
void EXTI15_10_IRQHandler(void) {
    if (EXTI->PR & (1 << 13)) {
        if (state == GREEN) {
            state = YELLOW;
            timer = 2;
            Led_Control(state);
        } else {
            flag = 1; // Ghi nhớ yêu cầu
        }
        EXTI->PR |= (1 << 13); // Xóa cờ ngắt
    }
}

// 4. Xử lý Ngắt Timer (Logic Đèn giao thông)
void TIM3_IRQHandler(void) {
    if (TIM3->SR & (1 << 0)) {
        timer--;
        if (timer <= 0) {
            switch (state) {
                case GREEN:
                    state = YELLOW;
                    timer = 2;
                    break;
                case YELLOW:
                    state = RED;
                    timer = (flag == 1) ? 8 : 5; // Cộng thêm 3s nếu có flag
                    flag = 0;
                    break;
                case RED:
                    state = GREEN;
                    timer = 5;
                    break;
            }
            Led_Control(state);
        }
        TIM3->SR &= ~(1 << 0); // Xóa cờ ngắt
    }
}

int main(void) {
    GPIO_init();
    Timer3_Init_up();
    Led_Control(state);

    while (1) {
        // CPU rảnh để thực hiện tác vụ khác
    }
}
