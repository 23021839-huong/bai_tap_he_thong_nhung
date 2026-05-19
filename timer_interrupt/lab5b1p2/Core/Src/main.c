
#include "stm32f4xx.h"

void delay_ms_main(uint32_t ms) {
    // Giá trị 4000 là con số ước lượng cho 1ms với clock 16MHz
    for (uint32_t i = 0; i < ms * 4000; i++) {
    }
}

void GPIO_Config(void) {
    // 1. Bật Clock cho Port A (bit 0) và Port B (bit 1) trong RCC_AHB1ENR
    RCC->AHB1ENR |= (1 << 0); // Bật Port A
    RCC->AHB1ENR |= (1 << 1); // Bật Port B

    // 2. Cấu hình PA5 là Output (LED 1)
    GPIOA->MODER &= ~(3 << 10); // Xóa bit 10,11
    GPIOA->MODER |=  (1 << 10); // Gán 01

    // 3. Cấu hình PB7 là Output (LED 2)
    // MODER7 nằm ở bit 14,15. Set 01 để làm Output
    GPIOB->MODER &= ~(3 << 14); // Xóa bit 14,15
    GPIOB->MODER |=  (1 << 14); // Gán 01
}

void TIM3_Config_500ms(void) {
    // 1. Bật Clock cho TIM3 (bit 1 trong RCC_APB1ENR)
    RCC->APB1ENR |= (1 << 1);

    // 2. Cài đặt Prescaler (PSC)
    // f = 16MHz / (15999 + 1) = 1000Hz (1ms tăng 1 đơn vị)
    TIM3->PSC = 16000 - 1;

    // 3. Cài đặt Auto-Reload Register (ARR)
    // Đếm đến 500 thì tràn (tương ứng 500ms)
    TIM3->ARR = 500 - 1;

    // 4. Bật ngắt Update (UIE là bit 0 trong thanh ghi DIER)
    TIM3->DIER |= (1 << 0);

    // 5. Cấu hình NVIC (Bật cổng ngắt của TIM3 trên nhân CPU)
    // TIM3_IRQn có số thứ tự là 29
    NVIC_EnableIRQ(TIM3_IRQn);

    // 6. Cho phép Timer bắt đầu đếm (CEN là bit 0 trong thanh ghi CR1)
    TIM3->CR1 |= (1 << 0);
}

// 7. Hàm phục vụ ngắt - Nơi thực hiện tác vụ định kỳ 500ms
void TIM3_IRQHandler(void) {
    // Kiểm tra cờ ngắt Update (UIF là bit 0 của thanh ghi SR)
    if (TIM3->SR & (1 << 0)) {
        // Đảo trạng thái LED PA5 (Bit 5 trong thanh ghi ODR)
        GPIOA->ODR ^= (1 << 5);

        // Xóa cờ ngắt (BẮT BUỘC ghi 0 vào bit 0 để thoát ngắt)
        TIM3->SR &= ~(1 << 0);
    }
}

int main(void) {
    // Khởi tạo các ngoại vi
    GPIO_Config();
    TIM3_Config_500ms();

    while (1) {
        // TÁC VỤ Ở MAIN: Nháy LED PB7 nhanh (ví dụ 100ms)
        GPIOB->ODR ^= (1 << 7);
        delay_ms_main(1000);

        // Bạn sẽ thấy dù delay_ms_main đang chạy làm treo main,
        // nhưng LED PA5 vẫn nháy chuẩn 500ms nhờ Ngắt Timer.
    }
}
