#ifndef RAYOS_DWT_REGS_H
#define RAYOS_DWT_REGS_H

#include "mmio.h"
#include "memory_map.h"

/* DWT registers */

#define DWT_CTRL   MMIO32(DWT_BASE + 0x00u)
#define DWT_CYCCNT MMIO32(DWT_BASE + 0x04u)

#define DWT_LAR MMIO32(DWT_BASE + 0xFB0u)
#define DWT_LSR MMIO32(DWT_BASE + 0xFB4u)

/* Core debug registers */

#define COREDEBUG_DEMCR MMIO32(COREDEBUG_BASE + 0x0Cu)

/* DWT control */

#define DWT_CTRL_CYCCNTENA BIT(0)
#define DWT_CTRL_NOCYCCNT  BIT(25)

/* Debug Exception and Monitor Control Register */

#define COREDEBUG_DEMCR_TRCENA BIT(24)

/* Lock Access Register */

#define DWT_LAR_UNLOCK_KEY 0xC5ACCE55u

#endif
