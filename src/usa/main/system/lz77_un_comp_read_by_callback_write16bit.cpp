// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x12 (LZ77UnCompReadByCallbackWrite16bit): unpacks LZ77 data that
// callbacks read, writing halfwords (for VRAM).
extern "C" asm void main_020004cc_usa_asm(void) {
    swi 0x12
    bx lr
}
