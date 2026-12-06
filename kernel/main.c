#include <stdint.h>

#include "registers.h"
#include "rcc.h"
#include "gpio.h"

#define LED_PORT GPIOB_BASE
#define LED_PIN  0u

volatile uint32_t data_test = 0x12345678u;
volatile uint32_t bss_test;
volatile uint32_t boot_status;

static void delay(volatile uint32_t cycles)
{
	while (cycles--)
	{
		__asm__ volatile ("nop");
	}
}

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

		for (;;)
		{
			__asm__ volatile ("nop");
		}
	}

	/* Enable GPIOB peripheral clock */
	rcc_enable_gpio(RCC_GPIOBEN);

	/* Configure PB0 */
	gpio_config_output(LED_PORT, LED_PIN);

	for (;;)
	{
		gpio_write(LED_PORT, LED_PIN, true);
		delay(4000000u);
		gpio_write(LED_PORT, LED_PIN, false);
		delay(4000000u);
	}
}
