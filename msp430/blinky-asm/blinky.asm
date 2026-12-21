;
; MSP430 BLinky
;
#include "msp430.h"

            .equ    WDTCTL,0x0120
            .equ    P1DIR,0x0022
            .equ    P1OUT,0x0021

            .text                           ; Program code section
            .global _main                   ; Define entry point

_main:      mov.w   #(WDTPW | WDTHOLD),&WDTCTL ; Stop watchdog timer
            bis.b   #1,&P1DIR               ; Set P1.0 to output direction

Mainloop:   xor.b   #1,&P1OUT               ; Toggle P1.0
            mov.w   #50000,R15              ; Load delay counter into R15
Delay:      dec.w   R15                     ; Decrement R15
            jnz     Delay                   ; Loop until R15 reaches zero
            jmp     Mainloop                ; Repeat forever

            .section .resetvec,"a",@progbits ; MSP430 reset vector
            .word   _main
            .end
