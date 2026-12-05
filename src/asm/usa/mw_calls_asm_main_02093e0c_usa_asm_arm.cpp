// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02093e0c_usa_asm(void) {
    add r1, r1, r0
    bic r0, r0, #0x1f
@02093e14:
    mcr p15, 0, r0, c7, c10, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt @02093e14
    bx lr
}
