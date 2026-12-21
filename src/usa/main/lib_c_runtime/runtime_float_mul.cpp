// CodeWarrior runtime library routine _fmul, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b38dc_usa_runtime_fmul(void) {
    eor r2, r0, r1
    and r2, r2, #0x80000000
    mov r12, #0xff
    ands r3, r12, r0, lsr #23
    mov r0, r0, lsl #8
    cmpne r3, #0xff
    beq @020b3958
    orr r0, r0, #0x80000000
    ands r12, r12, r1, lsr #23
    mov r1, r1, lsl #8
    cmpne r12, #0xff
    beq @020b3998
    orr r1, r1, #0x80000000
@020b3910:
    add r12, r3, r12
    umull r1, r3, r0, r1
    movs r0, r3
    addpl r0, r0, r0
    subpl r12, r12, #1
    subs r12, r12, #0x7f
    bmi @020b3a24
    cmp r12, #0xfe
    bge @020b3a90
    ands r3, r0, #0xff
    orr r0, r2, r0, lsr #8
    add r0, r0, r12, lsl #23
    tst r3, #0x80
    bxeq lr
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
@020b3958:
    cmp r3, #0
    beq @020b39ac
    movs r0, r0, lsl #1
    bne @020b3a80
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @020b398c
    cmp r12, #0xff
    blt @020b3a74
    cmp r1, #0
    beq @020b3a74
    b @020b3a80
@020b398c:
    cmp r1, #0
    beq @020b3a88
    b @020b3a74
@020b3998:
    cmp r12, #0
    beq @020b3a08
@020b39a0:
    movs r1, r1, lsl #1
    bne @020b3a80
    b @020b3a74
@020b39ac:
    movs r0, r0, lsl #1
    beq @020b39e4
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq @020b3a08
    cmp r12, #0xff
    beq @020b39a0
    orr r1, r1, #0x80000000
    b @020b3910
@020b39e4:
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @020b3ab4
    cmp r12, #0xff
    blt @020b3ab4
    cmp r1, #0
    beq @020b3a88
    b @020b3a80
@020b3a08:
    movs r1, r1, lsl #1
    beq @020b3ab4
    mov r1, r1, lsr #1
    clz r12, r1
    movs r1, r1, lsl r12
    rsb r12, r12, #1
    b @020b3910
@020b3a24:
    cmn r12, #0x18
    beq @020b3a6c
    bmi @020b3aac
    cmp r1, #0
    orrne r0, r0, #1
    mov r3, r0
    mov r0, r0, lsr #8
    rsb r12, r12, #0
    orr r0, r2, r0, lsr r12
    rsb r12, r12, #0x18
    movs r1, r3, lsl r12
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@020b3a6c:
    mov r0, r0, lsl #1
    b @020b3a9c
@020b3a74:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@020b3a80:
    mvn r0, #0x80000000
    bx lr
@020b3a88:
    mvn r0, #0x80000000
    bx lr
@020b3a90:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@020b3a9c:
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
@020b3aac:
    mov r0, r2
    bx lr
@020b3ab4:
    mov r0, r2
    bx lr
}
