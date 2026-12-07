#ifndef RAYOS_SCB_REGS_H
#define RAYOS_SCB_REGS_H

#include "mmio.h"
#include "memory_map.h"

/* Registers */

#define SCB_CPUID MMIO32(SCB_BASE + 0x00u)
#define SCB_ICSR  MMIO32(SCB_BASE + 0x04u)
#define SCB_VTOR  MMIO32(SCB_BASE + 0x08u)
#define SCB_AIRCR MMIO32(SCB_BASE + 0x0Cu)

#define SCB_SCR   MMIO32(SCB_BASE + 0x10u)
#define SCB_CCR   MMIO32(SCB_BASE + 0x14u)

#define SCB_SHPR1 MMIO32(SCB_BASE + 0x18u)
#define SCB_SHPR2 MMIO32(SCB_BASE + 0x1Cu)
#define SCB_SHPR3 MMIO32(SCB_BASE + 0x20u)

#define SCB_SHCSR MMIO32(SCB_BASE + 0x24u)
#define SCB_CFSR  MMIO32(SCB_BASE + 0x28u)
#define SCB_HFSR  MMIO32(SCB_BASE + 0x2Cu)

#define SCB_MMFAR MMIO32(SCB_BASE + 0x34u)
#define SCB_BFAR  MMIO32(SCB_BASE + 0x38u)

#define SCB_CPACR MMIO32(SCB_BASE + 0x88u)

/* Interrupt Control and State Register */

#define SCB_ICSR_PENDSTCLR BIT(25)
#define SCB_ICSR_PENDSTSET BIT(26)
#define SCB_ICSR_PENDSVCLR BIT(27)
#define SCB_ICSR_PENDSVSET BIT(28)

/* System Handler Control and State Register */

#define SCB_SHCSR_MEMFAULTENA BIT(16)
#define SCB_SHCSR_BUSFAULTENA BIT(17)
#define SCB_SHCSR_USGFAULTENA BIT(18)

/* HardFault Status Register */

#define SCB_HFSR_FORCED BIT(30)

/* Coprocessor Access Control Register */

#define SCB_CPACR_CP10_MASK (3u << 20u)
#define SCB_CPACR_CP11_MASK (3u << 22u)

#define SCB_CPACR_FPU_FULL \
	(SCB_CPACR_CP10_MASK | SCB_CPACR_CP11_MASK)

#endif
