// CodeWarrior runtime library routine _fadd, transcribed from the retail code.
extern "C" {
void target_020b3ad4(void);
}

extern "C" asm void main_020b2e10_usa_runtime_fadd(void) {
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi target_020b3ad4
    subs r12, r0, r1
    sublo r0, r0, r12
    addlo r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq @020b2eb0
    mov r12, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq @020b2ef0
@020b2e50:
    subs r12, r3, r12
    beq @020b2e68
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #1
@020b2e68:
    adds r0, r0, r1
    blo @020b2e88
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r3, r3, #1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq @020b2ff8
@020b2e88:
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
@020b2eb0:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq @020b2f14
    movs r0, r0, lsl #1
    bne @020b3024
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq @020b3018
    cmp r12, #0xff
    blt @020b3018
    cmp r1, #0
    beq @020b3018
    b @020b3024
@020b2ef0:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq @020b2f70
@020b2f08:
    movs r1, r1, lsl #1
    bne @020b3024
    b @020b3018
@020b2f14:
    movs r0, r0, lsl #1
    beq @020b2f4c
    mov r3, #1
    mov r0, r0, lsr #1
    mov r12, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq @020b2f70
    cmp r12, #0xff
    beq @020b2f08
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b @020b2e50
@020b2f4c:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r3, r3, #0xff
    beq @020b2fd8
    cmp r3, #0xff
    blt @020b2fd8
    cmp r0, #0
    beq @020b3018
    b @020b3010
@020b2f70:
    movs r1, r1, lsl #1
    beq @020b2fe0
    mov r1, r1, lsr #1
    mov r12, #1
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    cmp r0, #0
    bmi @020b2e50
    adds r0, r0, r1
    blo @020b2fa4
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r12, r12, #1
@020b2fa4:
    cmp r0, #0
    subge r12, r12, #1
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r12, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
@020b2fd8:
    mov r0, r1
    bx lr
@020b2fe0:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
@020b2ff8:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@020b3010:
    mvn r0, #0x80000000
    bx lr
@020b3018:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
@020b3024:
    mvn r0, #0x80000000
    bx lr
}
