// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020942dc_usa_asm(void) {
    mrc p15, 0, r0, c9, c1, 0
    ldr r1, =0xfffff000
    and r0, r0, r1
    bx lr
}
