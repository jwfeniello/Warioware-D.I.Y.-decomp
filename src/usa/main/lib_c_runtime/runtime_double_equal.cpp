// CodeWarrior runtime library routine _deq, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b32a4_usa_runtime_deq(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @020b330c
    cmn r12, r3, lsl #1
    bhs @020b3320
@020b32b8:
    orrs r12, r3, r1
    bmi @020b32e8
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    movne r0, #0
    bx lr
@020b32d4:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@020b32e8:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    movne r0, #0
    bx lr
@020b330c:
    bne @020b32d4
    cmp r0, #0
    bhi @020b32d4
    cmn r12, r3, lsl #1
    blo @020b32b8
@020b3320:
    bne @020b32d4
    cmp r2, #0
    bhi @020b32d4
    b @020b32b8
}
