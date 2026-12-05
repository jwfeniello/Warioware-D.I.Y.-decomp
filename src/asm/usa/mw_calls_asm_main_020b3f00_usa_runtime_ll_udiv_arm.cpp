// CodeWarrior runtime library routine _ll_udiv, transcribed from the retail code.
extern "C" {
void target_020b3dc4(void);
void target_020b417c(void);
}

extern "C" asm void main_020b3f00_usa_runtime_ll_udiv(void) {
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #0
    b @020b3f14
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #1
@020b3f14:
    orrs r5, r3, r2
    bne @020b3f24
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
@020b3f24:
    orrs r5, r1, r3
    bne target_020b3dc4
    mov r1, r2
    bl target_020b417c
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
}
