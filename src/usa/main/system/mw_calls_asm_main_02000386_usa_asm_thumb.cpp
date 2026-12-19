// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x0D (Sqrt): the integer square root.
extern "C" asm void main_02000386_usa_asm(void) {
    swi 0xd
    bx lr
}
