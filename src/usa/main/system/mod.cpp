// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x09 (Div): signed division; returns the remainder, which the BIOS
// leaves in r1.
extern "C" asm void main_020002ae_usa_asm(void) {
    swi 9
    add r0, r1, #0
    bx lr
}
