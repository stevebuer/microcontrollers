;
; PIC12F675 Blinky
; Steve Buer
; Olympic College
;
	RADIX DEC
	ERRORLEVEL 0, -302
	include <p12f675.inc>

; Configuration word: internal 4MHz oscillator, WDT off, MCLR as digital I/O

	__CONFIG _INTRC_OSC_NOCLKOUT & _WDT_OFF & _PWRTE_ON & _MCLRE_OFF & _BODEN_OFF & _CP_OFF & _CPD_OFF

; Constants

LED0 	EQU 0x04	 		; LED Pin 5 (GPIO2)

; RAM Addresses 0x20 - 0x5F (64 bytes)

COUNT	EQU 0x20			; loop count variable

; main program

        clrf GPIO  		; Setup GPIO Bank 0

	movlw 0x07		; Comparator control CM2:CM0 --> off
	movwf CMCON

	bsf STATUS, RP0 	; Switch to Bank 1

	clrf ANSEL 		; Select digital I/O not A/D converter input for AN0:AN3

 	movlw 0 		; All pins output
 	movwf TRISIO

LOOP:	movlw 255		; load loop count
 	movwf COUNT		; decrement and compare

	nop			; do work

	decf COUNT, F		; decrement reg fil

	btfss STATUS, Z		; check zero flag, skip next if zero flag is 1
	goto LOOP

BLINK:	movlw LED0

	goto LOOP

	END 
