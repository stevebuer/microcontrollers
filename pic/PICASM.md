# PIC Assembly Language Notes

Syntax notes for [gputils assembler](https://gputils.sourceforge.io/gputils.pdf).

## File structure

* Column 1: label or symbol name
* Column 2: operation

## Commond Instructions

* w : working register (accumulator)
* f : register file address (0x00 -> 0x7f)
* b : bit address
* k : literal
* d : dest 0 (w) or 1 (f)

Common instructions: bit oriented, byte oriented, literal & control

Bit:

* BCF (bit clear f)
* BSF (bit set f)
* BTFSC
* BTFSS

Byte:

* CLEARF (clear f)
* CLEARW (clear w)
* ADDWF (add w and f)
* MOVF
* MOVWF

Literal / Control:

* ADDLW (add literal and w)
* MOVLW (move literal to w)
* CALL
* GOTO
* RETURN
* RETLW


## References
