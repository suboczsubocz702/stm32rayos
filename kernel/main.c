#include <stdint.h>

volatile uint32_t data_test = 0x12345678u;
volatile uint32_t bss_test;
volatile uint32_t boot_status;

int main(void)
{
	if (data_test == 0x12345678u &&
			bss_test == 0u &&
			boot_status == 0u)
	{
		boot_status = 0xB007C0DEu;
	}
	else
	{
		boot_status = 0xDEADBEEFu;
	}

	for (;;)
	{
		__asm__ volatile ("nop");
	}
}
