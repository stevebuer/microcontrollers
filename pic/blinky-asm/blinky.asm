;
; PIC12F675 Blinky
; Steve Buer
; Olympic College
;

ERRORLEVEL 0, -302

include <p12f675.inc>

; config word: internal osc, WDT off, MCLR as digital I/O

	__CONFIG _INTRC_OSC_NOCLKOUT & _WDT_OFF & _PWRTE_ON & _MCLRE_OFF & _BODEN_OFF & _CP_OFF & _CPD_OFF

; constants

LED0 	equ 0x01		; LED on GP0

; RAM addresses 0x20 - 0x5F (64 bytes)

cnt	equ 0x20		; loop count variable

; main
	org 0

	movlw 0x07		; Comparator control CM2:CM0 off
	movwf CMCON

	bsf STATUS, RP0 	; Switch to Bank 1

	clrf ANSEL 		; Select digital I/O not A/D converter input for AN0:AN3

 	movlw 0 		; All pins output
 	movwf TRISIO
	
	bcf STATUS, RP0 	; Return to Bank 0

	clrf GPIO		; clear outputs

led_off:	
	movlw LED0
	movwf GPIO
	call delay

led_on:
	movlw 0
	movwf GPIO
	call delay

	goto led_off

; delay routine -- can put count in w.

delay:	
	movlw .255		; load loop count
 	movwf cnt		; decrement and compare
loop:
	nop			; do work

	decf cnt, F		; decrement reg fil

	btfss STATUS, Z		; check zero flag, skip next if flag = 1
	goto loop

	return

; eof
	end
