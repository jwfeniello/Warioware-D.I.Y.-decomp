// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x09 (Div): signed division; the quotient.
extern "C" asm void main_020000e8_usa_asm(void) {
    swi 9
    bx lr
}
