/*
 * Steve Buer
 * Olympic College
 *
 * command interpreter
 *
 */

#include <stdio.h>
#include <stdint.h>
#include "forth.h"

char tokenbuf[32];

/* shell-style command dispatch */

static void usage()
{
	puts("j <addr>");		/* jump to address */
	puts(".h (forth)");		/* forth help */
}

void init_command()
{
	puts("micro-mon: v0.1");
}

void process_command(char *s)
{
	strncpy(tokenbuf, s, 32);

	char *token = strtok(tokenbuf, " ");

	if (token != NULL) {

		puts("PARSED");
		        printf("Token: %s\n", token);
	}

	if (*s == '?')
		return usage();
	if (*s == 'T' && *++s == 'E')
		puts("ok");
	else
		puts("err");
}
