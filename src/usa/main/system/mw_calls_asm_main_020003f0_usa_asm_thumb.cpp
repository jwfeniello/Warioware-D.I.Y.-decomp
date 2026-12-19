// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x14 (RLUnCompReadNormalWrite8bit): unpacks run-length data,
// writing bytes.
extern "C" asm void main_020003f0_usa_asm(void) {
    swi 0x14
    bx lr
}
