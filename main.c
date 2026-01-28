#define PERIPHERAL_BASE (0x40000000U)

#define APB2_BASE (PERIPHERAL_BASE + 0x10000U)
#define GPIOC_BASE (APB2_BASE + 0x1000U)

#define AHB_BASE (PERIPHERAL_BASE + 0x18000U)
#define RCC_BASE (AHB_BASE + 0x9000U)

#define RCC_APB2ENR_OFFSET (0x18U)
#define RCC_APB2ENR ((volatile uint32_t*) (RCC_BASE + RCC_APB2ENR_OFFSET))
#define RCC_APB2ENR_GPIOCEN (4U)

#define GPIO_CRH_OFFSET (0x04U)
#define GPIOC_CRH ((volatile uint32_t*) (GPIOC_BASE + GPIO_CRH_OFFSET))
#define GPIO_CRH_MODE13_CNF13 (20U)

#define GPIO_ODR_OFFSET (0x0CU)
#define GPIOC_ODR ((volatile uint32_t*) (GPIOC_BASE + GPIO_ODR_OFFSET))

#define LED_PIN 13

#include <stdint.h>

void main(void)
{
 
    // 外设时钟使能
  *RCC_APB2ENR |= (1 << RCC_APB2ENR_GPIOCEN);

  // do two dummy reads after enabling the peripheral clock, as per the errata
  volatile uint32_t dummy;
  dummy = *(RCC_APB2ENR);
  dummy = *(RCC_APB2ENR);

  *GPIOC_CRH |= (6 << GPIO_CRH_MODE13_CNF13);
  
  while(1)
  {
    *GPIOC_ODR ^= (1 << LED_PIN);
    for (uint32_t i = 0; i < 1000000; i++);
  }

}