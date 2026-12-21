// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x00 (SoftReset): restarts the program.
extern "C" asm void main_02000460_usa_asm(void) {
    swi 0
    bx lr
}
