#include <msp430.h>
#include "uart.h"

void uart_init(void)
{
	P1SEL |= BIT1 | BIT2;
	P1SEL2 |= BIT1 | BIT2;

	UCA0CTL1 |= UCSWRST;
	UCA0CTL1 |= UCSSEL_2;
	UCA0BR0 = 104;
	UCA0BR1 = 0;
	UCA0MCTL = UCBRS0;
	UCA0CTL1 &= ~UCSWRST;
}

void uart_putc(char c)
{
	while (!(IFG2 & UCA0TXIFG))
		;
	UCA0TXBUF = c;
}

void uart_puts(const char *s)
{
	while (*s)
		uart_putc(*s++);
}

void uart_put_u8(uint8_t value)
{
	char digits[3];
	uint8_t count = 0;

	do {
		digits[count++] = (char)('0' + value % 10);
		value /= 10;
	} while (value);

	while (count)
		uart_putc(digits[--count]);
}
