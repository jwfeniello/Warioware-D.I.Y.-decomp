// CodeWarrior runtime library routine, transcribed from the retail code.
extern "C" {
void target_020b1eac(void);
}

extern "C" asm void main_020b1e64_usa_asm(void) {
    stmfd sp!, {r3, lr}
    sub sp, sp, #8
    ldr r12, [r0]
    mov r3, r1
    mov r1, r12, lsl #0x1f
    movs r1, r1, lsr #0x1f
    ldrne r12, [r0, #4]
    bne @020b1e90
    ldrb r1, [r0]
    mov r1, r1, lsl #0x18
    mov r12, r1, lsr #0x19
@020b1e90:
    str r2, [sp]
    mov r1, #0
    mov r2, r12
    str r1, [sp, #4]
    bl target_020b1eac
    add sp, sp, #8
    ldmfd sp!, {r3, pc}
}
