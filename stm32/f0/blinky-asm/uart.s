@ 
@ stm32f0 serial port routines for blinky
@ 

.syntax unified
.cpu cortex-m0
.thumb

.include "stm32f0_reg.inc"

.global init_uart

@ serial buffers and indexes

.section .bss
.align 2

rx_buffer:  
	.space 32
tx_buffer:  
	.space 32
rx_head:    
	.space 4
rx_tail:    
	.space 4
tx_head:    
	.space 4
tx_tail:    
	.space 4

@ subroutines

init_uart:

	@ enable clock

uart_tx:

	@ to do 

uart_rx:

	@ to do
