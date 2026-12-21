// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x10 (BitUnPack): expands packed fields of 1-8 bits to wider ones.
extern "C" asm void main_02000076_usa_asm(void) {
    swi 0x10
    bx lr
}
