// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020942f0_usa_asm(void) {
    mrc p15, 0, r0, c1, c0, 0
    orr r0, r0, #1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
}
