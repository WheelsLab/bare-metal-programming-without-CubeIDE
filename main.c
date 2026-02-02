#include "stm32f1xx.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>

uint32_t ticks;

void clock_init(void);
void delay_ms(uint32_t milliseconds);

void main(void)
{
  clock_init(); // 72 MHz = 72,000,000 ticks per second
  usart_init(USART3);

  // 1 kHz = 72,000,000 / 72000
  SysTick_Config(SystemCoreClock / 1000); // 两次 Systick 中断间隔的时钟嘀嗒数
  __enable_irq();

  // 外设时钟使能
  RCC->APB2ENR |= (1 << RCC_APB2ENR_IOPCEN_Pos);

  // do two dummy reads after enabling the peripheral clock, as per the errata
  volatile uint32_t dummy;
  dummy = RCC->APB2ENR;
  dummy = RCC->APB2ENR;

  GPIOC->CRH = (GPIOC->CRH & ~GPIO_CRH_MODE13_Msk) | GPIO_CRH_MODE13_1;
  GPIOC->CRH = (GPIOC->CRH & ~GPIO_CRH_CNF13_Msk) | GPIO_CRH_CNF13_0;
  
  while(1)
  {
    GPIOC->ODR ^=  GPIO_ODR_ODR13_Msk;
    printf("[%f]Hello, World!\r\n", (float)ticks/1000.0f);
    delay_ms(500);
  }

}

/**
 * @brief 配置时钟为最高频率 72MHz
 * @note 
 *         [HSE晶振初始化] → 等待 HSE 就绪
 *               │
 *         [Flash延迟配置] ← 依据目标HCLK
 *               │
 *         [PLL配置] → 关闭PLL → 配置倍频 → 开启PLL → 等待就绪
 *               │
 *         [AHB/APB分频器] → 确保 PCLK 不超过最大值
 *               │
 *         [SYSCLK切换] → 切换到PLL → 等待切换完成
 *               │
 *         [更新SystemCoreClock]
 *
 */
void clock_init(void){
  // Step 1：启用 HSE 晶振
  // 确保 HSEBYP = 0 → 晶振模式
  RCC->CR &= ~RCC_CR_HSEBYP;
  // 开启 HSE
  RCC->CR |= RCC_CR_HSEON;
  // 等待 HSE 就绪
  while(!(RCC->CR & RCC_CR_HSERDY));

  // Step 2：配置 Flash 延迟（72 MHz 对应 2 WS）
  // 参考手册，72 MHz HCLK，VDD=3.3V → FLASH_LATENCY_2
  FLASH->ACR &= ~FLASH_ACR_LATENCY;        // 清零延迟位
  FLASH->ACR |= FLASH_ACR_LATENCY_2;       // 设置2个等待状态

  // Step 3：配置 PLL（倍频器 + 时钟源）
  // 禁用 PLL
  RCC->CR &= ~RCC_CR_PLLON;
  while(RCC->CR & RCC_CR_PLLRDY);          // 等待 PLL 关闭
  // 设置 PLL 来源和倍频
  // PLLSRC = HSE, PLLXTPRE = HSE预分频, PLLMUL = x9
  RCC->CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMULL);
  RCC->CFGR |= RCC_CFGR_PLLSRC;           // HSE 作为 PLL 输入
  RCC->CFGR |= RCC_CFGR_PLLMULL9;         // PLL 倍频 9
  // 开启 PLL
  RCC->CR |= RCC_CR_PLLON;
  while(!(RCC->CR & RCC_CR_PLLRDY));      // 等待 PLL 就绪

  // Step 4：配置 AHB / APB 分频器
  // HCLK = SYSCLK / 1
  RCC->CFGR &= ~RCC_CFGR_HPRE;  
  RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
  // PCLK1 = HCLK / 2 (APB1最大36MHz)
  RCC->CFGR &= ~RCC_CFGR_PPRE1;
  RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;
  // PCLK2 = HCLK / 1
  RCC->CFGR &= ~RCC_CFGR_PPRE2;
  RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

  // Step 5：切换 SYSCLK 到 PLL
  // 切换 SYSCLK 到 PLL
  RCC->CFGR &= ~RCC_CFGR_SW;              // 清 SW 位
  RCC->CFGR |= RCC_CFGR_SW_PLL;           // SYSCLK = PLL
  // 等待切换完成
  while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

  // Step 6：更新 SystemCoreClock（CMSIS）
  SystemCoreClockUpdate();
}

void systick_handler()
{
  ticks++;
}

void delay_ms(uint32_t milliseconds)
{
  uint32_t start = ticks;
  uint32_t end = start + milliseconds;

  if (end < start) // handle overflow
  {
    while (ticks > start); // wait for ticks to wrap around to zero
  }

  while (ticks < end);
}