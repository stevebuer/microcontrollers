;
; PIC12F675 Serial TX 9600 baud
;
; Steve Buer
; Clark College
;

ERRORLEVEL 0, -302

include <p12f675.inc>

        __CONFIG _INTRC_OSC_NOCLKOUT & _WDT_OFF & _PWRTE_ON & _MCLRE_OFF & _BODEN_OFF & _CP_OFF & _CPD_OFF

LED_PIN	equ	0x01
TX_PIN	equ	0x02

cblock  0x20
	led_state
	str_idx
        tx_shift
        tx_bits
endc

; main -- init()

	org 0

	movlw 0x07		; comparator off
	movwf CMCON

	bsf STATUS, RP0

	clrf ANSEL 		; analog input off

 	clrf TRISIO		; all pins output
	
	bcf STATUS, RP0 

	clrf GPIO		; clear outputs

	movlw 0x03		; LED off, TX idle high
	movwf GPIO

; main -- while(1)

loop:
	movlw 'U'
	call uart_tx_w

	goto loop

; transmit character in W

uart_tx_w:
	movwf   tx_shift
	movlw   .8
	movwf   tx_bits

	; Start bit (0)

	bcf     GPIO, TX_PIN
	call    bit_delay

tx_loop:
	rrf     tx_shift, F     ; LSB -> CARRY
	btfsc   STATUS, C
	goto    send_one

send_zero:
	bcf     GPIO, TX_PIN
	goto    after_pin

send_one:
	bsf     GPIO, TX_PIN
	nop                     ; balance branch cycle count if needed

after_pin:
	call    bit_delay_adj   ; account for loop/branch overhead
	decfsz  tx_bits, F
	goto    tx_loop

	; Stop bit (1)

	bsf     GPIO, TX_PIN
	call    bit_delay
	return

; To do

bit_delay_adj:
bit_delay:
	nop
	return

; eof
	end
