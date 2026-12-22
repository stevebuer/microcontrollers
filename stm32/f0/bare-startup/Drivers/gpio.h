/* Cortex M0 GPIO driver */

#ifndef GPIO_H
#define GPIO_H

/* GPIO configuration enums */

typedef enum {
    GPIO_INPUT  = 0,
    GPIO_OUTPUT = 1,
    GPIO_AF     = 2,
    GPIO_ANALOG = 3
} GPIO_mode_t;

typedef enum {
    GPIO_NOPULL = 0,
    GPIO_PULLUP = 1,
    GPIO_PULLDOWN = 2
} GPIO_pull_t;

/* API */

void gpio_enable(GPIO_t *port);
void gpio_mode(GPIO_t *port, uint8_t pin, GPIO_mode_t mode);
void gpio_pull(GPIO_t *port, uint8_t pin, GPIO_pull_t pull);
void gpio_write(GPIO_t *port, uint8_t pin, uint8_t value);
uint8_t gpio_read(GPIO_t *port, uint8_t pin);

#endif
