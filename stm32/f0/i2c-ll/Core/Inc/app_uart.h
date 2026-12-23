#ifndef APP_UART_H
#define APP_UART_H

#include <stdint.h>

void AppUart_Init(void);
void AppUart_SendString(const char *str);
void AppUart_Printf(const char *fmt, ...);

#endif
