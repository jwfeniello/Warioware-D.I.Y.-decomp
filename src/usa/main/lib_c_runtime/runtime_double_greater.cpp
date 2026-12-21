// CodeWarrior runtime library routine _dgr, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b30cc_usa_runtime_dgr(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @020b3140
    cmn r12, r3, lsl #1
    bhs @020b3154
@020b30e0:
    orrs r12, r3, r1
    bmi @020b3110
    cmp r1, r3
    cmpeq r0, r2
    movhi r0, #1
    movls r0, #0
    bx lr
@020b30fc:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@020b3110:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movhi r0, #1
    movls r0, #0
    bx lr
@020b3140:
    bne @020b30fc
    cmp r0, #0
    bhi @020b30fc
    cmn r12, r3, lsl #1
    blo @020b30e0
@020b3154:
    bne @020b30fc
    cmp r2, #0
    bhi @020b30fc
    b @020b30e0
}
