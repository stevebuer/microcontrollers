#ifndef BMP180_PORT_H
#define BMP180_PORT_H

#include "bmp180.h"

/* 
 * Initializes the bmp180_t struct with our I2C bus functions and calls bmp180_init(). 
 * 
 * Call this after I2C1_Init() has run. 
 */

s8 BMP180_PortInit(struct bmp180_t *bmp180);

#endif
