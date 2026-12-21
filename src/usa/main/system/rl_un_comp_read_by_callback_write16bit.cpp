// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x15 (RLUnCompReadByCallbackWrite16bit): unpacks run-length data
// that callbacks read, writing halfwords (for VRAM).
extern "C" asm void main_0200079e_usa_asm(void) {
    swi 0x15
    bx lr
}
