// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_027fffb0[];
}

extern "C" asm void main_02092c0c_usa_asm(void) {
    ldr r3, =target_027fffb0
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    bne @02092c24
    b @02092c28
@02092c24:
    mov r0, #0x40
@02092c28:
    bne @02092c50
    add r3, r3, #4
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    ldr r0, =0xfffffffd
    beq @02092c48
    b @02092c4c
@02092c48:
    bx lr
@02092c4c:
    mov r0, #0x60
@02092c50:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
}
