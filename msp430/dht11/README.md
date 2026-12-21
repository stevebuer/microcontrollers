# DHT11 Driver

Import of DHT11 driver from: https://github.com/bafeigum/DHT11-Library-for-MSP430

Small fixes to port to msp430gcc on Linux

The app sends each successful DHT11 reading over UART at 9600 baud:

```text
RH=45.0% Temp=24.0C checksum=OK
```

UART uses UCA0 on P1.2 (TX) with P1.1 (RX) configured as the serial pins.

## Protocol and Timing

All communication is via a one-wire DATA bus.

1. Start Signal

* MCU pulls low for minumum 18ms
* MCU pulls high and waits for 20-40 μs
* DHT pulls low for 80 μs
* DHT pulls high for 80 μs

2. Data Transmisstion

* DHT pulls low for 50 μs tx start
* DHT pulls high for 70 μs to signal a '1' bit **or** 26-28 μs for '0' bit

3. Data bus returns to idle high

## References

1. [Bryce Feigum's driver](https://github.com/bafeigum/DHT11-Library-for-MSP430)
2. [DHT11 datasheet](https://www.mouser.com/datasheet/2/758/DHT11-Technical-Data-Sheet-Translated-Version-1143054.pdf)
