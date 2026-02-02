#include "usart.h"

void usart_init(USART_TypeDef *usart) {
    RCC->APB1ENR |= RCC_APB1ENR_USART3EN;  // 开启 USART3 时钟
    // do two dummy reads after enabling the peripheral clock, as per the errata
    volatile uint32_t dummy;
    dummy = RCC->APB1ENR;
    dummy = RCC->APB1ENR;

    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;    // 开启 GPIOB 时钟
    // do two dummy reads after enabling the peripheral clock, as per the errata
    dummy = RCC->APB2ENR;
    dummy = RCC->APB2ENR;

    // 配置 PB10 (TX) 为复用推挽输出，50MHz 速度
    GPIOB->CRH &= ~(GPIO_CRH_CNF10 | GPIO_CRH_MODE10); 
    GPIOB->CRH |= (GPIO_CRH_CNF10_1 | GPIO_CRH_MODE10); 

    // 配置 PB11 (RX) 为浮空输入
    GPIOB->CRH &= ~(GPIO_CRH_CNF11 | GPIO_CRH_MODE11);
    GPIOB->CRH |= (GPIO_CRH_CNF11_0); 

    // USART3->BRR = (234 << 4) | 6 ; // 设置波特率 9600
    USART3->BRR = (19 << 4) | 9; // 设置波特率 115200
    USART3->CR1 |= (USART_CR1_UE | USART_CR1_TE | USART_CR1_RE); // 使能 USART、发送和接收

    // Dummy write, because the first byte seems to always be dropped
    // USART3->DR = 0;
    // while (!(USART3->SR & USART_SR_TC));
}

void usart_write(USART_TypeDef *usart, char c) {
    while (!(usart->SR & USART_SR_TXE));
    usart->DR = c;
}