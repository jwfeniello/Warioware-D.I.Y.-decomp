// CodeWarrior runtime library routine _dleq, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b3164_usa_runtime_dleq(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @020b31e4
    cmn r12, r3, lsl #1
    bhs @020b31f8
@020b3178:
    orrs r12, r3, r1
    bmi @020b31ac
    cmp r1, r3
    cmpeq r0, r2
    movls r0, #1
    movhi r0, #0
    bx lr
@020b3194:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@020b31ac:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #1
    bne @020b31d0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bxeq lr
@020b31d0:
    cmp r3, r1
    cmpeq r2, r0
    movls r0, #1
    movhi r0, #0
    bx lr
@020b31e4:
    bne @020b3194
    cmp r0, #0
    bhi @020b3194
    cmn r12, r3, lsl #1
    blo @020b3178
@020b31f8:
    bne @020b3194
    cmp r2, #0
    bhi @020b3194
    b @020b3178
}
