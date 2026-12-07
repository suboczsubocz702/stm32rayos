#ifndef RAYOS_PWR_REGS_H
#define RAYOS_PWR_REGS_H

#include "mmio.h"
#include "memory_map.h"

/* Registers */

#define PWR_CSR1 MMIO32(PWR_BASE + 0x04u)
#define PWR_CR3  MMIO32(PWR_BASE + 0x0Cu)
#define PWR_D3CR MMIO32(PWR_BASE + 0x18u)

/* PWR_CR3 */

#define PWR_CR3_BYPASS BIT(0)
#define PWR_CR3_LDOEN  BIT(1)
#define PWR_CR3_SMPSEN BIT(2)

/* PWR_D3CR */

#define PWR_D3CR_VOSRDY BIT(13)

#define PWR_D3CR_VOS_POS  14u
#define PWR_D3CR_VOS_MASK (0x3u << PWR_D3CR_VOS_POS)

#endif
