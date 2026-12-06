
#include "gpio.h"
#include "registers.h"

void gpio_set_mode(uint32_t port,
		uint8_t pin,
		gpio_mode_t mode)
{
	if (pin >= 16u)
		return;

	uint32_t shift = pin * 2u;
	uint32_t value = GPIO_MODER(port);

	value &= ~(3u << shift);
	value |= ((uint32_t)mode & 3u) << shift;

	GPIO_MODER(port) = value;
}

void gpio_config_output(uint32_t port,
		uint8_t pin)
{
	if (pin >= 16u)
		return;

	uint32_t shift = pin * 2u;

	/* Initial output state: LOW */
	GPIO_BSRR(port) = BIT(pin + 16u);

	/* Push-pull output */
	GPIO_OTYPER(port) &= ~BIT(pin);

	/* Low output speed */
	GPIO_OSPEEDR(port) &= ~(3u << shift);

	/* No pull-up or pull-down */
	GPIO_PUPDR(port) &= ~(3u << shift);

	/* Enable output mode */
	gpio_set_mode(port, pin, GPIO_MODE_OUTPUT);
}

void gpio_write(uint32_t port,
		uint8_t pin,
		bool state)
{
	if (pin >= 16u)
		return;

	if (state)
		GPIO_BSRR(port) = BIT(pin);
	else
		GPIO_BSRR(port) = BIT(pin + 16u);
}

bool gpio_read(uint32_t port,
		uint8_t pin)
{
	if (pin >= 16u)
		return false;

	return (GPIO_IDR(port) & BIT(pin)) != 0u;
}

void gpio_toggle(uint32_t port,
		uint8_t pin)
{
	if (pin >= 16u)
		return;

	bool state = (GPIO_ODR(port) & BIT(pin)) != 0u;

	gpio_write(port, pin, !state);
}

