// CodeWarrior runtime library routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b3330_usa_asm(void) {
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bhs @020b3398
    cmn r12, r3, lsl #1
    bhs @020b33ac
@020b3344:
    orrs r12, r3, r1
    bmi @020b3374
    cmp r1, r3
    cmpeq r0, r2
    movne r0, #1
    moveq r0, #0
    bx lr
@020b3360:
    mov r0, #1
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
@020b3374:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movne r0, #1
    moveq r0, #0
    bx lr
@020b3398:
    bne @020b3360
    cmp r0, #0
    bhi @020b3360
    cmn r12, r3, lsl #1
    blo @020b3344
@020b33ac:
    bne @020b3360
    cmp r2, #0
    bhi @020b3360
    b @020b3344
}
