# PIC Assembly Language Notes

Syntax notes for [gputils assembler](https://gputils.sourceforge.io/gputils.pdf).

## .asm file structure

* Column 1: label or symbol name
* Column 2: operation

## Mnemonic arguments

* w : working register (accumulator)
* f : register file address (0x00 -> 0x7f)
* b : bit position
* k : literal
* d : dest 0 (W) or 1 (f)

### Bit Instructions

Read byte, set bit, write back.

| Mnemonic | Description | Function | Flags |
| --- | --- | --- | -- |
| BCF f,b | clear b in f | 0 ⟶ f[b] | |
| BSF f,b | set b in f | 1 ⟶ f[b] | |

### Arithmetic and Logic

| Mnemonic | Description | Function | Flags |
| --- | --- | --- | -- |
| ADDLW k | literal plus W | k + W ⟶ d | C,DC,Z |
| ADDWF f,d | W plus f | f + W ⟶ W | C,DC,Z |
| SUBLW k | literal minus W | k - W ⟶ d | C,DC,Z |
| SUBWF f,d | W minus f | f - W ⟶ W | C,DC,Z |
| ANDLW k | literal AND W | k & W ⟶ W | Z |
| ANDWF f,d | W AND f | W & f ⟶ d | Z |
| IORLW k | literal OR W | k \| W ⟶ W | Z |
| IORFW f,d | f OR W | f \| W ⟶ d | Z |
| XORLW k | literal XOR w | k ^ W ⟶ W | Z |
| XORWF f,d | W XOR f | W ^ f ⟶ d | Z |
| INCF f,d | increment f | f + 1 ⟶ d | C |
| DECF f,d | decrement f | f - 1 ⟶ d | C |
| RLF f,d | rotate f | left thru carry | C |
| RRF f,d | rotate f | right thru carry | C |
| COMPF f,d | complement f | f' ⟶ d | C |

### Data Transfer

All data transfer is between **W** and an **f** register.

| Mnemonic | Description | Function | Flags |
| --- | --- | --- | -- |
| MOVLW k | move literal to W | k ⟶ W | |
| MOVWF k | move W to f | W ⟶ f | |
| MOVF f,d | move f | f ⟶ d | Z |
| CLEARW | clear W | 0 ⟶ W | Z |
| CLEARF | clear f | 0 ⟶ f | Z |

### Conditional and Flow

No conditional branching, only single skip conditional.

| Mnemonic | Description | Function | Flags |
| --- | --- | --- | --- |
| BTFSC f,b | bit test file, skip if clear | | |
| BTFSS f,b | bit test file, skip if set | | | |
| DECFSZ f,d | decrement f, skip if 0 | | |
| INCFSZ f,d | increment f, skip if 0 | | |
| GOTO k | jump | k ⟶ PC ||
| CALL k | call subroutine k | PC+1 ⟶ TOS, k ⟶ PC ||
| RETURN | return from subr. | | |
| RETLW k | return with literal in w | k ⟶ W, TOS ⟶ PC ||
| RETFIE | return from interrupt | | | 

### Core Control

| Mnemonic | Description | Function | Flags |
| --- | --- | --- | --- |
| NOP | no operation | | |
| TRIS f | load tristate port f | w ⟶ I/O reg f ||
| CLEARWDT | no operation | | |
| SLEEP | no operation | | |

## References

1. [Programming and Customizing the PIC Microcontroller](https://www.futurlec.com/books/custpicbook.shtml)
