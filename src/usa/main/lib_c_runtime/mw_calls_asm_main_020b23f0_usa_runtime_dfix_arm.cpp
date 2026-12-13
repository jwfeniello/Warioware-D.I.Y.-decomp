// CodeWarrior runtime library routine _dfix, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b23f0_usa_runtime_dfix(void) {
    bic r3, r1, #0x80000000
    ldr r2, =0x41e
    subs r2, r2, r3, lsr #20
    ble @020b242c
    cmp r2, #0x20
    bge @020b2424
    mov r3, r1, lsl #0xb
    orr r3, r3, #0x80000000
    orr r3, r3, r0, lsr #21
    cmp r1, #0
    mov r0, r3, lsr r2
    rsbmi r0, r0, #0
    bx lr
@020b2424:
    mov r0, #0
    bx lr
@020b242c:
    mvn r0, r1, asr #31
    add r0, r0, #0x80000000
    bx lr
}
