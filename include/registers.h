#ifndef REGISTERS_H
#define REGISTERS_H

#include <stdint.h>

/* Memory-mapped I/O */
#define MMIO32(addr) \
	(*(volatile uint32_t *)(uintptr_t)(addr))

#define BIT(n) (1u << (n))

/* Peripheral base addresses */
#define RCC_BASE    0x58024400u

#define GPIOA_BASE  0x58020000u
#define GPIOB_BASE  0x58020400u
#define GPIOC_BASE  0x58020800u
#define GPIOD_BASE  0x58020C00u
#define GPIOE_BASE  0x58021000u
#define GPIOF_BASE  0x58021400u
#define GPIOG_BASE  0x58021800u
#define GPIOH_BASE  0x58021C00u
#define GPIOI_BASE  0x58022000u
#define GPIOJ_BASE  0x58022400u
#define GPIOK_BASE  0x58022800u

/* RCC registers */
#define RCC_AHB4ENR MMIO32(RCC_BASE + 0xE0u)

/* GPIO clock enable bits */
#define RCC_GPIOAEN BIT(0)
#define RCC_GPIOBEN BIT(1)
#define RCC_GPIOCEN BIT(2)
#define RCC_GPIODEN BIT(3)
#define RCC_GPIOEEN BIT(4)
#define RCC_GPIOFEN BIT(5)
#define RCC_GPIOGEN BIT(6)
#define RCC_GPIOHEN BIT(7)
#define RCC_GPIOIEN BIT(8)
#define RCC_GPIOJEN BIT(9)
#define RCC_GPIOKEN BIT(10)

/* GPIO register offsets */
#define GPIO_MODER(base)   MMIO32((base) + 0x00u)
#define GPIO_OTYPER(base)  MMIO32((base) + 0x04u)
#define GPIO_OSPEEDR(base) MMIO32((base) + 0x08u)
#define GPIO_PUPDR(base)   MMIO32((base) + 0x0Cu)
#define GPIO_IDR(base)     MMIO32((base) + 0x10u)
#define GPIO_ODR(base)     MMIO32((base) + 0x14u)
#define GPIO_BSRR(base)    MMIO32((base) + 0x18u)
#define GPIO_LCKR(base)    MMIO32((base) + 0x1Cu)
#define GPIO_AFRL(base)    MMIO32((base) + 0x20u)
#define GPIO_AFRH(base)    MMIO32((base) + 0x24u)

#endif

