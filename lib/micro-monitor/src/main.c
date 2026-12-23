/*
 * Steve's micro-monitor
 */

#include <stdio.h>
#include "machine.h"

#define PROMPT '>'
	
char *line = NULL;

int main(void)
{
	init_system();

	init_serial();

	init_command();

	while (1) {

		putchar(PROMPT); putchar(' ');

		line = readline_serial();

		process_command(line);
	}

	return 0;
}
