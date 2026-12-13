// CodeWarrior runtime library routine _ll_ufrom_d, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b243c_usa_runtime_ll_ufrom_d(void) {
    tst r1, #0x80000000
    bne @020b24a0
    ldr r2, =0x43e
    subs r2, r2, r1, lsr #20
    blt @020b24b8
    cmp r2, #0x40
    bge @020b2494
    mov r12, r1, lsl #0xb
    orr r12, r12, #0x80000000
    orr r12, r12, r0, lsr #21
    cmp r2, #0x20
    ble @020b247c
    sub r2, r2, #0x20
    mov r1, #0
    mov r0, r12, lsr r2
    bx lr
@020b247c:
    mov r3, r0, lsl #0xb
    mov r1, r12, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #0x20
    orr r0, r0, r12, lsl r2
    bx lr
@020b2494:
    mov r1, #0
    mov r0, #0
    bx lr
@020b24a0:
    cmn r1, #0x100000
    cmpeq r0, #0
    bhi @020b24b8
    mov r1, #0
    mov r0, #0
    bx lr
@020b24b8:
    mvn r1, #0
    mvn r0, #0
    bx lr
}
