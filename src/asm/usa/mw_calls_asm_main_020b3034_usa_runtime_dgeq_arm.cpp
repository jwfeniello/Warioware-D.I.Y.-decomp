// CodeWarrior runtime library routine _dgeq, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b3034_usa_runtime_dgeq(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @020b30a8
    cmn r12, r3, lsl #1
    bhs @020b30bc
@020b3048:
    orrs r12, r3, r1
    bmi @020b3078
    cmp r1, r3
    cmpeq r0, r2
    movhs r0, #1
    movlo r0, #0
    bx lr
@020b3064:
    mov r0, #0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
@020b3078:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #1
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movhs r0, #1
    movlo r0, #0
    bx lr
@020b30a8:
    bne @020b3064
    cmp r0, #0
    bhi @020b3064
    cmn r12, r3, lsl #1
    blo @020b3048
@020b30bc:
    bne @020b3064
    cmp r2, #0
    bhi @020b3064
    b @020b3048
}
