/*
 * Read keypad via some parallel IO
 *
 */

#define NUM_KEYS 12

static char keys[NUM_KEYS] = {
	'1','2','3',
	'4','5','6',
	'7','8','9',
	'*','0','#'
};

char scan_keys()
{
	return keys[NUM_KEYS - 1];
}
