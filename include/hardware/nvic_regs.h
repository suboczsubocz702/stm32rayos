#ifndef RAYOS_NVIC_REGS_H
#define RAYOS_NVIC_REGS_H

#include "mmio.h"
#include "memory_map.h"

/* Interrupt registers */

#define NVIC_ISER(n) MMIO32(NVIC_BASE + 0x000u + 4u * (n))
#define NVIC_ICER(n) MMIO32(NVIC_BASE + 0x080u + 4u * (n))

#define NVIC_ISPR(n) MMIO32(NVIC_BASE + 0x100u + 4u * (n))
#define NVIC_ICPR(n) MMIO32(NVIC_BASE + 0x180u + 4u * (n))

#define NVIC_IABR(n) MMIO32(NVIC_BASE + 0x200u + 4u * (n))

#define NVIC_IPR(irq) MMIO8(NVIC_BASE + 0x300u + (irq))

/* Interrupt index and mask */

#define NVIC_IRQ_INDEX(irq) ((irq) / 32u)
#define NVIC_IRQ_BIT(irq)   BIT((irq) % 32u)

/* Implemented priority bits */

#define NVIC_PRIORITY_BITS 4u

#endif
