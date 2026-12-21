// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x0F (IsDebugger): whether the program runs on a debugging unit.
extern "C" asm void main_020006de_usa_asm(void) {
    swi 0xf
    bx lr
}
