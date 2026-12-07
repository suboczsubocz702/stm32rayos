#ifndef RAYOS_MEMORY_MAP_H
#define RAYOS_MEMORY_MAP_H

/* STM32H755 peripherals */

#define RCC_BASE       0x58024400u
#define PWR_BASE       0x58024800u
#define FLASH_REG_BASE 0x52002000u

#define GPIOA_BASE     0x58020000u
#define GPIOB_BASE     0x58020400u
#define GPIOC_BASE     0x58020800u
#define GPIOD_BASE     0x58020C00u
#define GPIOE_BASE     0x58021000u
#define GPIOF_BASE     0x58021400u
#define GPIOG_BASE     0x58021800u
#define GPIOH_BASE     0x58021C00u
#define GPIOI_BASE     0x58022000u
#define GPIOJ_BASE     0x58022400u
#define GPIOK_BASE     0x58022800u

/* Cortex-M7 core peripherals */

#define SYSTICK_BASE   0xE000E010u
#define NVIC_BASE      0xE000E100u
#define SCB_BASE       0xE000ED00u
#define DWT_BASE       0xE0001000u
#define COREDEBUG_BASE 0xE000EDF0u

#endif
