#include "rcc.h"
#include "registers.h"

void rcc_enable_gpio(uint32_t mask)
{
	RCC_AHB4ENR |= mask;
	(void)RCC_AHB4ENR;
}
