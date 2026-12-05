// CodeWarrior runtime library routine _fsub, transcribed from the retail code.
extern "C" {
void target_020b2e1c(void);
}

extern "C" asm void main_020b3ac8_usa_runtime_fsub(void) {
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi target_020b2e1c
    subs r12, r0, r1
    eorlo r12, r12, #0x80000000
    sublo r0, r0, r12
    addlo r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq @020b3bf0
    mov r12, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq @020b3c30
@020b3b0c:
    subs r12, r3, r12
    beq @020b3b54
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl @020b3b98
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@020b3b54:
    subs r0, r0, r1
    beq @020b3cfc
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0
    bgt @020b3b88
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
@020b3b88:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@020b3b98:
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0
    bgt @020b3bc4
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
@020b3bc4:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@020b3bf0:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq @020b3c58
    movs r0, r0, lsl #1
    bne @020b3d30
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @020b3d24
    cmp r12, #0xff
    blt @020b3d24
    cmp r1, #0
    beq @020b3d38
    b @020b3d30
@020b3c30:
    cmp r12, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq @020b3cc0
@020b3c48:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #1
    bne @020b3d30
    b @020b3d24
@020b3c58:
    movs r0, r0, lsl #1
    beq @020b3c90
    mov r0, r0, lsr #1
    mov r3, #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq @020b3cc0
    cmp r12, #0xff
    beq @020b3c48
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b @020b3b0c
@020b3c90:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r2, r3, #0xff
    beq @020b3cb4
    cmp r2, #0xff
    blt @020b3cdc
    cmp r0, #0
    bne @020b3d1c
    b @020b3d24
@020b3cb4:
    cmp r0, #0
    beq @020b3cfc
    b @020b3cdc
@020b3cc0:
    movs r1, r1, lsl #1
    beq @020b3ce4
    mov r1, r1, lsr #1
    mov r12, #1
    orr r12, r12, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b @020b3b0c
@020b3cdc:
    mov r0, r1
    bx lr
@020b3ce4:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@020b3cfc:
    mov r0, #0
    bx lr
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@020b3d1c:
    mvn r0, #0x80000000
    bx lr
@020b3d24:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@020b3d30:
    mvn r0, #0x80000000
    bx lr
@020b3d38:
    mvn r0, #0x80000000
    bx lr
}
