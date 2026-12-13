// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02093dbc_usa_asm(void) {
    mov r12, #0
    mov r1, #0
@02093dc4:
    mov r0, #0
@02093dc8:
    orr r2, r1, r0
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r2, c7, c14, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt @02093dc8
    add r1, r1, #0x40000000
    cmp r1, #0
    bne @02093dc4
    bx lr
}
