// CodeWarrior runtime library routine _dls, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b3208_usa_runtime_dls(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @020b3280
    cmn r12, r3, lsl #1
    bhs @020b3294
@020b321c:
    orrs r12, r3, r1
    bmi @020b324c
    cmp r1, r3
    cmpeq r0, r2
    movlo r0, #1
    movhs r0, #0
    bx lr
@020b3238:
    mov r0, #0
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@020b324c:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    bne @020b326c
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
@020b326c:
    cmp r3, r1
    cmpeq r2, r0
    movlo r0, #1
    movhs r0, #0
    bx lr
@020b3280:
    bne @020b3238
    cmp r0, #0
    bhi @020b3238
    cmn r12, r3, lsl #1
    blo @020b321c
@020b3294:
    bne @020b3238
    cmp r2, #0
    bhi @020b3238
    b @020b321c
}
