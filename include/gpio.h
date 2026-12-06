#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
	GPIO_MODE_INPUT     = 0,
	GPIO_MODE_OUTPUT    = 1,
	GPIO_MODE_ALTERNATE = 2,
	GPIO_MODE_ANALOG    = 3
} gpio_mode_t;

void gpio_set_mode(uint32_t port, 
		uint8_t pin,
		gpio_mode_t mode);

void gpio_config_output(uint32_t port,
		uint8_t pin);

void gpio_write(uint32_t port,
		uint8_t pin,
		bool state);

bool gpio_read(uint32_t port,
		uint8_t pin);

void gpio_toggle(uint32_t port,
		uint8_t pin);

#endif

