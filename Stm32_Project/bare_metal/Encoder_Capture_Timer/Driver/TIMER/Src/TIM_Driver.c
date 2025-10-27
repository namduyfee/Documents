
#include "TIM_Driver.h"


// TIM1 control 4 motor 
void config_TIM1(void) 
{
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN; 

    TIM1->ARR = 10-1; 
    TIM1->PSC = 6-1; 

    // center-aligned 
    TIM1->CR1 |= 1<<5; 
    TIM1->CR1 |= 1<<6; 
    // set bit MOE
    TIM1->BDTR |= 1<<15; 							

    // channel 1 PWM mode 1 
    TIM1->CCMR1 &= 0xFFF0; 
    TIM1->CCMR1 |= 0x60; 
    // channel 2 PWM mode 1 
    TIM1->CCMR1 &= 0xF0FF; 
    TIM1->CCMR1 |= 0x6000; 
    // channel 3 PWM mode 1 
    TIM1->CCMR2 &= 0xFFF0; 
    TIM1->CCMR2 |= 0x60; 
    // channel 4 PWM mode 1  
    TIM1->CCMR2 &= 0xF0FF;  
    TIM1->CCMR2 |= 0x6000; 

    // set bit UG 
    TIM1->EGR |= 1; 			
    // enable counter 
    TIM1->CR1 |= 1; 												
}

// timer 2 read color sensor
void config_TIM2(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
   // 2. Reset các thanh ghi điều khiển TIM2
    TIM2->CR1   = 0;
    TIM2->SMCR  = 0;
    TIM2->CCMR1 = 0;
    TIM2->CCER  = 0;

    TIM2->CR1 |= 1<<9;

    // 3. Cấu hình cơ bản cho timer
    TIM2->PSC = 72-1;     // Chia prescaler lớn -> f_DTS thấp -> lọc hiệu quả hơn
    TIM2->ARR = 0xFFFF;       // Auto-reload max

    // 4. Cấu hình Input Capture Channel 1
    TIM2->CCMR1 &= ~(0xFF);        // Xóa CC1S, IC1PSC, IC1F
    TIM2->CCMR1 |= (1 << 0);       // CC1S = 01 (IC1 mapped to TI1)
    TIM2->CCMR1 |= (0b0100 << 4);  // IC1F = 1111 (lọc mạnh nhất: 8 mẫu, f_sample = f_DTS/32)

    // 5. Cấu hình Slave Mode: External Clock Mode 1, nguồn là TI1FP1
    TIM2->SMCR &= ~(0b111 << 4);   // Xóa TS bits
    TIM2->SMCR |=  (0b101 << 4);   // TS = 101 (Filtered TI1FP1)
    TIM2->SMCR &= ~(0b111);        // Xóa SMS bits
    TIM2->SMCR |=  (0b111);        // SMS = 111 (External Clock Mode 1)

    // 6. Bắt cạnh xuống trên TI1
    TIM2->CCER |= (1 << 1);        // CC1P = 1 (Falling edge)
    TIM2->CCER |= (1 << 0);        // CC1E = 1 (Enable capture)

/*
    //	// slave mode : reset 
    TIM2->SMCR |= 1<<2; 
    TIM2->SMCR |= 0x60; 

    // channel 2 input capture 
    // TI2 map IC2 

    TIM2->CCMR1 |= 1<<8; 
    // enable capture 
    TIM2->CCER |= 1<<4; 
*/
    TIM2->EGR |= 1; 
    TIM2->CR1 |= 1; 
}
    
/* 
 * TIM3 control servo use channel 1 and channel 2
 * cycle 20 ms
 */
void config_TIM3(void) 
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;   

    TIM3->ARR = 10000-1; 

    if( (clockOfHCLK / clockOfPCLK2) == 1) {
        TIM3->PSC = ( ((clockOfPCLK2 * 1) / ((TIM3->ARR) + 1)) / 50 ) - 1; 
    } 
    else {

        TIM3->PSC = ( ((clockOfPCLK2 * 2) / ((TIM3->ARR) + 1)) / 50 ) - 1;
    }

    TIM3->CCMR1 |= ( (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2) | (TIM_CCMR1_OC2M_1 | TIM_CCMR1_OC2M_2) ); 

    TIM3->EGR |= TIM_EGR_UG;  
    TIM3->CR1 |= TIM_CR1_CEN; 
}

void config_TIM4(void) 
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    
    // config TIM4
    TIM4->ARR = 2000-1; 
    TIM4->PSC = 72-1; 
    TIM4->EGR |= 1; 
    TIM4->CR1 |= 1; 
}

// Hàm toggle LED
void toggle_led(void) 
{
    GPIOC->ODR ^= (1 << 13);
    delayUs(1000000); 

}
    
void delayUs(uint32_t us) 
{
    
    while(us) {
    // SysTick->VAL = 0; 
        TIM4->CNT = 0; 
        while(TIM4->CNT == 0); 
        us--; 
    }
}



