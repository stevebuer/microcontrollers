/*
 * 8051 Command Interpreter
 *
 * Steve Buer
 * Olympic College
 * August 2026
 *
 */

#include <mcs51/at89x52.h>
#include <stdio.h>
#include "command.h"
#include "uart.h"

static void inline usage()
{
	puts("l \tled on/off");
}

void led_cmd()
{
	P2_0 ^= 1;
}

void process_command(void)
{
	/* copy command and clear buffer */

	char c = cmd_buf;

	cmd_buf = 0;

	/* process command */

	switch (c) {

		case 'l':
			led_cmd();
			break;
		case 'h':
		case '?':
		default:
			usage();
	}


	puts("ok");
}
