// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x0C (CpuFastSet): copies or fills memory in blocks of 32 bytes.
extern "C" asm void main_020005a6_usa_asm(void) {
    swi 0xc
    bx lr
}
