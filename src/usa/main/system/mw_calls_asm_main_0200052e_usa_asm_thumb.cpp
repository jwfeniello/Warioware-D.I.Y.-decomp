// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x06 (Halt): stops the CPU until an interrupt.
extern "C" asm void main_0200052e_usa_asm(void) {
    swi 6
    bx lr
}
