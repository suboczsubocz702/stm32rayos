#ifndef RAYOS_MMIO_H
#define RAYOS_MMIO_H

#include <stdint.h>

#define MMIO32(addr) \
	(*(volatile uint32_t *)(uintptr_t)(addr))

#define MMIO8(addr) \
	(*(volatile uint8_t *)(uintptr_t)(addr))

#define BIT(n) (UINT32_C(1) << (n))

#define FIELD_PREP(mask, pos, val) \
	(((uint32_t)(val) & (uint32_t)(mask)) << (pos))

#define FIELD_GET(mask, pos, val) \
	(((uint32_t)(val) >> (pos)) & (uint32_t)(mask))

#endif
