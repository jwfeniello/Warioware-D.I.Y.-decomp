// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x0B (CpuSet): copies or fills memory in halfwords or words.
extern "C" asm void main_0200013e_usa_asm(void) {
    swi 0xb
    bx lr
}
