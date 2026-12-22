;
; PIC12F675 EEPROM write
;
; Steve Buer
; Clark College
;

include <p12f675.inc>

ERRORLEVEL 0, -302

; 128 bytes of internal Data EEPROM (0x00–0x7F) are accessed 
; through 4 registers, all in Bank 1 (STATUS, RP0 = 1)
; * EEADR — address (0x00–0x7F)
; * EEDATA — byte to write (or byte just read)
; * EECON1 — control flags (WREN, WR, RD)
; * EECON2 — dummy register for the 0x55 / 0xAA unlock sequence

addr	equ 0x20
val	equ 0x21

; main -- store a test string

	org 0

	movlw 'T'		; load first letter
	movwf val
	movlw .0		; first eeprom address
	movwf addr 
	call ee_write

	movlw 'E'		; load first letter
	movwf val
	movlw .1		; first eeprom address
	movwf addr 
	call ee_write

	movlw 'S'		; load first letter
	movwf val
	movlw .2		; first eeprom address
	movwf addr 
	call ee_write

	movlw 'T'		; load first letter
	movwf val
	movlw .3		; first eeprom address
	movwf addr 
	call ee_write

loop:
	goto loop		; done here

; addr holds the EEPROM address and val holds the byte to save (both in RAM):

ee_write:
	banksel EECON1          ; Bank 1 for all EE* registers

wait_wr:
	btfsc   EECON1, WR      ; Wait if a previous write is still running
	goto    wait_wr

	movf    addr, W         ; Load address
	movwf   EEADR
	movf    val, W          ; Load data byte
	movwf   EEDATA

	bsf     EECON1, WREN    ; Enable writes
	bcf     INTCON, GIE     ; Disable interrupts during unlock!

	movlw   0x55            ; Required magic unlock sequence
	movwf   EECON2
	movlw   0xAA
	movwf   EECON2
	bsf     EECON1, WR      ; Start the internal write cycle

	bsf     INTCON, GIE     ; Re-enable interrupts (if you use them)
	bcf     EECON1, WREN    ; Disable writes for safety

	banksel GPIO            ; Back to Bank 0
	return

; caveats:
;
; 1. the 0x55 / 0xAA sequence cannot be interrupted or hardware aborts the write. Disable/re-enable interrupts.
; 2. writes are slow (~4 ms) -- polling EECON1, WR at the start of ee_write lets your main code keep running.
; 3. turning off WREN prevents stray writes on EEPROM.
	
	end
