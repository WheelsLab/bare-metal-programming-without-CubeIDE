#define SRAM_START (0x20000000U)
#define SRAM_SIZE (20U * 1024U)
#define SRAM_END (SRAM_START + SRAM_SIZE)
#define STACK_POINTER_INIT_ADDRESS (SRAM_END)
#define ISR_VECTOR_SIZE_WORDS 84

#include <stdint.h>


void reset_handler(void);
void default_handler(void);

// Cortex-M System Exception handlers
void nmi_handler(void) __attribute__((weak, alias("default_handler")));
void hard_fault_handler(void) __attribute__((weak, alias("default_handler")));
void bus_fault_handler(void) __attribute__((weak, alias("default_handler")));
void usage_fault_handler(void) __attribute__((weak, alias("default_handler")));
void svcall_handler(void) __attribute__((weak, alias("default_handler")));
void debug_monitor_handler(void) __attribute__((weak, alias("default_handler")));
void pendsv_handler(void) __attribute__((weak, alias("default_handler")));
void systick_handler(void) __attribute__((weak, alias("default_handler")));

// STM32F104C8T6 interrupt handlers
/* Window Watchdog */
void wwdg_handler(void)             __attribute__((weak, alias("default_handler")));

/* PVD through EXTI Line detect */
void pvd_handler(void)              __attribute__((weak, alias("default_handler")));

/* Tamper */
void tamper_handler(void)           __attribute__((weak, alias("default_handler")));

/* RTC */
void rtc_handler(void)              __attribute__((weak, alias("default_handler")));

/* Flash */
void flash_handler(void)            __attribute__((weak, alias("default_handler")));

/* RCC */
void rcc_handler(void)              __attribute__((weak, alias("default_handler")));

/* EXTI Line 0..4 */
void exti0_handler(void)            __attribute__((weak, alias("default_handler")));
void exti1_handler(void)            __attribute__((weak, alias("default_handler")));
void exti2_handler(void)            __attribute__((weak, alias("default_handler")));
void exti3_handler(void)            __attribute__((weak, alias("default_handler")));
void exti4_handler(void)            __attribute__((weak, alias("default_handler")));

/* DMA1 Channels */
void dma1_channel1_handler(void)    __attribute__((weak, alias("default_handler")));
void dma1_channel2_handler(void)    __attribute__((weak, alias("default_handler")));
void dma1_channel3_handler(void)    __attribute__((weak, alias("default_handler")));
void dma1_channel4_handler(void)    __attribute__((weak, alias("default_handler")));
void dma1_channel5_handler(void)    __attribute__((weak, alias("default_handler")));
void dma1_channel6_handler(void)    __attribute__((weak, alias("default_handler")));
void dma1_channel7_handler(void)    __attribute__((weak, alias("default_handler")));

/* ADC */
void adc1_2_handler(void)            __attribute__((weak, alias("default_handler")));

/* USB / CAN */
void usb_hp_can1_tx_handler(void)   __attribute__((weak, alias("default_handler")));
void usb_lp_can1_rx0_handler(void)  __attribute__((weak, alias("default_handler")));
void can1_rx1_handler(void)         __attribute__((weak, alias("default_handler")));
void can1_sce_handler(void)         __attribute__((weak, alias("default_handler")));

/* EXTI Line 9..5 */
void exti9_5_handler(void)           __attribute__((weak, alias("default_handler")));

/* TIM1 */
void tim1_brk_handler(void)          __attribute__((weak, alias("default_handler")));
void tim1_up_handler(void)           __attribute__((weak, alias("default_handler")));
void tim1_trg_com_handler(void)      __attribute__((weak, alias("default_handler")));
void tim1_cc_handler(void)           __attribute__((weak, alias("default_handler")));

/* TIM2..TIM4 */
void tim2_handler(void)              __attribute__((weak, alias("default_handler")));
void tim3_handler(void)              __attribute__((weak, alias("default_handler")));
void tim4_handler(void)              __attribute__((weak, alias("default_handler")));

/* I2C */
void i2c1_ev_handler(void)           __attribute__((weak, alias("default_handler")));
void i2c1_er_handler(void)           __attribute__((weak, alias("default_handler")));
void i2c2_ev_handler(void)           __attribute__((weak, alias("default_handler")));
void i2c2_er_handler(void)           __attribute__((weak, alias("default_handler")));

/* SPI */
void spi1_handler(void)              __attribute__((weak, alias("default_handler")));
void spi2_handler(void)              __attribute__((weak, alias("default_handler")));

/* USART */
void usart1_handler(void)            __attribute__((weak, alias("default_handler")));
void usart2_handler(void)            __attribute__((weak, alias("default_handler")));
void usart3_handler(void)            __attribute__((weak, alias("default_handler")));

/* EXTI Line 15..10 */
void exti15_10_handler(void)          __attribute__((weak, alias("default_handler")));

/* RTC Alarm */
void rtc_alarm_handler(void)          __attribute__((weak, alias("default_handler")));

/* USB Wakeup */
void usb_wakeup_handler(void)         __attribute__((weak, alias("default_handler")));

/* Boot from RAM */
void bootram_handler(void)            __attribute__((weak, alias("default_handler")));

uint32_t isr_vector[ISR_VECTOR_SIZE_WORDS] __attribute__((section(".isr_vector"))) = {
  STACK_POINTER_INIT_ADDRESS,
  (uint32_t)&reset_handler,
  (uint32_t)&nmi_handler,
  (uint32_t)&hard_fault_handler,
  (uint32_t)&bus_fault_handler,
  (uint32_t)&usage_fault_handler,
  0,
  0,
  0,
  0,
  0,
  (uint32_t)&svcall_handler,
  (uint32_t)&debug_monitor_handler,
  0,
  (uint32_t)&pendsv_handler,
  (uint32_t)&systick_handler,
  // continue adding device interrupt handlers
  /* STM32F10x device interrupts (IRQ0 = offset 16) */
  (uint32_t)&wwdg_handler,               /* 0  WWDG */
  (uint32_t)&pvd_handler,                /* 1  PVD */
  (uint32_t)&tamper_handler,             /* 2  TAMPER */
  (uint32_t)&rtc_handler,                /* 3  RTC */
  (uint32_t)&flash_handler,              /* 4  FLASH */
  (uint32_t)&rcc_handler,                /* 5  RCC */
  (uint32_t)&exti0_handler,              /* 6  EXTI0 */
  (uint32_t)&exti1_handler,              /* 7  EXTI1 */
  (uint32_t)&exti2_handler,              /* 8  EXTI2 */
  (uint32_t)&exti3_handler,              /* 9  EXTI3 */
  (uint32_t)&exti4_handler,              /* 10 EXTI4 */
  (uint32_t)&dma1_channel1_handler,      /* 11 DMA1 Channel 1 */
  (uint32_t)&dma1_channel2_handler,      /* 12 DMA1 Channel 2 */
  (uint32_t)&dma1_channel3_handler,      /* 13 DMA1 Channel 3 */
  (uint32_t)&dma1_channel4_handler,      /* 14 DMA1 Channel 4 */
  (uint32_t)&dma1_channel5_handler,      /* 15 DMA1 Channel 5 */
  (uint32_t)&dma1_channel6_handler,      /* 16 DMA1 Channel 6 */
  (uint32_t)&dma1_channel7_handler,      /* 17 DMA1 Channel 7 */
  (uint32_t)&adc1_2_handler,             /* 18 ADC1 & ADC2 */
  (uint32_t)&usb_hp_can1_tx_handler,     /* 19 USB HP / CAN1 TX */
  (uint32_t)&usb_lp_can1_rx0_handler,    /* 20 USB LP / CAN1 RX0 */
  (uint32_t)&can1_rx1_handler,           /* 21 CAN1 RX1 */
  (uint32_t)&can1_sce_handler,           /* 22 CAN1 SCE */
  (uint32_t)&exti9_5_handler,             /* 23 EXTI9_5 */
  (uint32_t)&tim1_brk_handler,            /* 24 TIM1 BRK */
  (uint32_t)&tim1_up_handler,             /* 25 TIM1 UP */
  (uint32_t)&tim1_trg_com_handler,        /* 26 TIM1 TRG COM */
  (uint32_t)&tim1_cc_handler,             /* 27 TIM1 CC */
  (uint32_t)&tim2_handler,                /* 28 TIM2 */
  (uint32_t)&tim3_handler,                /* 29 TIM3 */
  (uint32_t)&tim4_handler,                /* 30 TIM4 */
  (uint32_t)&i2c1_ev_handler,             /* 31 I2C1 EV */
  (uint32_t)&i2c1_er_handler,             /* 32 I2C1 ER */
  (uint32_t)&i2c2_ev_handler,             /* 33 I2C2 EV */
  (uint32_t)&i2c2_er_handler,             /* 34 I2C2 ER */
  (uint32_t)&spi1_handler,                /* 35 SPI1 */
  (uint32_t)&spi2_handler,                /* 36 SPI2 */
  (uint32_t)&usart1_handler,              /* 37 USART1 */
  (uint32_t)&usart2_handler,              /* 38 USART2 */
  (uint32_t)&usart3_handler,              /* 39 USART3 */
  (uint32_t)&exti15_10_handler,            /* 40 EXTI15_10 */
  (uint32_t)&rtc_alarm_handler,            /* 41 RTC Alarm */
  (uint32_t)&usb_wakeup_handler,           /* 42 USB Wakeup */

  0, 0, 0, 0, 0, 0, 0,                     /* Reserved */
  (uint32_t)&bootram_handler               /* BootRAM */
};

extern uint32_t _etext, _sdata, _edata, _sbss, _ebss, _sidata;
void main(void);
void __libc_init_array();

void default_handler(void)
{
  while(1);
}

void reset_handler(void)
{
  // Copy .data from FLASH to SRAM
  uint32_t data_size = (uint32_t)&_edata - (uint32_t)&_sdata;
  uint8_t *flash_data = (uint8_t*) &_sidata; // Data load address (in flash)
  uint8_t *sram_data = (uint8_t*) &_sdata; // Data virtual address (in sram)
  
  for (uint32_t i = 0; i < data_size; i++)
  {
    sram_data[i] = flash_data[i];
  }

  // Zero-fill .bss section in SRAM
  uint32_t bss_size = (uint32_t)&_ebss - (uint32_t)&_sbss;
  uint8_t *bss = (uint8_t*) &_sbss;

  for (uint32_t i = 0; i < bss_size; i++)
  {
    bss[i] = 0;
  }
  
  __libc_init_array();
  main();
}