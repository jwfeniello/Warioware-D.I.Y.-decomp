// MIi_CpuCopyFast: an asm function in the SDK sources
// (tools/NitroSDK/libraries/mi/src/mi_memory.c), transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020955c4_usa_asm(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10}
    add r10, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
@020955d4:
    cmp r1, r12
    blt @020955e0
    b @020955e4
@020955e0:
    ldmia r0!, {r2, r3, r4, r5, r6, r7, r8, r9}
@020955e4:
    blt @020955ec
    b @020955f0
@020955ec:
    stmia r1!, {r2, r3, r4, r5, r6, r7, r8, r9}
@020955f0:
    blt @020955d4
@020955f4:
    cmp r1, r10
    blt @02095600
    b @02095604
@02095600:
    ldmia r0!, {r2}
@02095604:
    blt @0209560c
    b @02095610
@0209560c:
    stmia r1!, {r2}
@02095610:
    blt @020955f4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10}
    bx lr
}
