/* UART Loopback Test */

#include <msp430.h>

int main(void) 
{
	// Stop watchdog timer
	WDTCTL = WDTPW | WDTHOLD;       

	// 1. Calibrate DCO to 1 MHz
	BCSCTL1 = CALBC1_1MHZ;
	DCOCTL  = CALDCO_1MHZ;

	// 2. Heartbeat LED on P1.0
	P1DIR |= BIT0;

	// 3. Configure P1.1 (RX) and P1.2 (TX) for USCI_A0
	P1SEL  |= BIT1 | BIT2;
	P1SEL2 |= BIT1 | BIT2;

	// 4. Configure USCI_A0 for 9600 baud @ 1 MHz
	UCA0CTL1 |= UCSWRST;            // Hold in reset
	UCA0CTL1 |= UCSSEL_2;           // SMCLK (1 MHz)
	UCA0BR0   = 104;                // 1MHz / 9600 = 104.16
	UCA0BR1   = 0;
	UCA0MCTL  = UCBRS0;             // Modulation UCBRSx = 1
	UCA0CTL1 &= ~UCSWRST;           // Release from reset

	while (1) {

		while (!(IFG2 & UCA0TXIFG)); // Wait for TX buffer ready

		UCA0TXBUF = 'A';             // Send 'A'
		P1OUT ^= BIT0;               // Toggle red LED
		__delay_cycles(500000);      // Wait 0.5s
	}
}
