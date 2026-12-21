// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x11 (LZ77UnCompReadNormalWrite8bit): unpacks LZ77 data, writing
// bytes.
extern "C" asm void main_02000742_usa_asm(void) {
    swi 0x11
    bx lr
}
