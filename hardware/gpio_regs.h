#ifndef RAYOS_GPIO_REGS_H
#define RAYOS_GPIO_REGS_H

#include "mmio.h"
#include "memory_map.h"

/* Registers */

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

/* GPIO configuration masks */
/* Valid pin range: 0-15 */

#define GPIO_MODE_POS(pin)   (2u * (pin))
#define GPIO_MODE_MASK(pin)  (3u << GPIO_MODE_POS(pin))

#define GPIO_SPEED_MASK(pin) (3u << GPIO_MODE_POS(pin))
#define GPIO_PULL_MASK(pin)  (3u << GPIO_MODE_POS(pin))

/* Atomic set and reset */

#define GPIO_BSRR_SET(pin)   BIT(pin)
#define GPIO_BSRR_RESET(pin) BIT((pin) + 16u)

/* Alternate functions */

#define GPIO_AF_POS(pin)  (4u * ((pin) % 8u))
#define GPIO_AF_MASK(pin) (0xFu << GPIO_AF_POS(pin))

#endif
