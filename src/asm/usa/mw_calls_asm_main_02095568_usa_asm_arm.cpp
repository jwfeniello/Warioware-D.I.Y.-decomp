// MIi_CpuClearFast: an asm function in the SDK sources (tools/NitroSDK/libraries/mi/src/mi_memory.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02095568_usa_asm(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9}
    add r9, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
@02095594:
    cmp r1, r12
    blt @020955a0
    b @020955a4
@020955a0:
    stmia r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
@020955a4:
    blt @02095594
@020955a8:
    cmp r1, r9
    blt @020955b4
    b @020955b8
@020955b4:
    stmia r1!, {r0}
@020955b8:
    blt @020955a8
    ldmfd sp!, {r4, r5, r6, r7, r8, r9}
    bx lr
}
