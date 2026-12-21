// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x04 (IntrWait): waits until one of the given interrupts has
// happened.
extern "C" asm void main_02000602_usa_asm(void) {
    swi 4
    bx lr
}
