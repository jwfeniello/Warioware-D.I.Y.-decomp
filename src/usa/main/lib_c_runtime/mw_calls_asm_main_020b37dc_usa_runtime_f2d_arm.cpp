// CodeWarrior runtime library routine _f2d, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b37dc_usa_runtime_f2d(void) {
    and r2, r0, #0x80000000
    mov r12, r0, lsr #0x17
    mov r3, r0, lsl #9
    ands r12, r12, #0xff
    beq @020b380c
    cmp r12, #0xff
    beq @020b3838
@020b37f8:
    add r12, r12, #0x380
    mov r0, r3, lsl #0x14
    orr r1, r2, r3, lsr #12
    orr r1, r1, r12, lsl #20
    bx lr
@020b380c:
    cmp r3, #0
    bne @020b3820
    mov r1, r2
    mov r0, #0
    bx lr
@020b3820:
    mov r3, r3, lsr #1
    clz r12, r3
    movs r3, r3, lsl r12
    rsb r12, r12, #1
    add r3, r3, r3
    b @020b37f8
@020b3838:
    cmp r3, #0
    bhi @020b3850
    ldr r1, =0x7ff00000
    orr r1, r1, r2
    mov r0, #0
    bx lr
@020b3850:
    mvn r0, #0
    bic r1, r0, #0x80000000
    bx lr
}
