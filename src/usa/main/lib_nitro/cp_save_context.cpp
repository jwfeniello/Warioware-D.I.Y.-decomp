// CP_SaveContext: an asm function in the SDK sources (tools/NitroSDK/libraries/cp/src/cp_context.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_0209a660_usa_asm(void) {
    ldr r1, =0x4000290
    stmdb sp!, {r4}
    ldmia r1, {r2, r3, r4, r12}
    stmia r0!, {r2, r3, r4, r12}
    ldrh r12, [r1, #-0x10]
    add r1, r1, #0x28
    ldmia r1, {r2, r3}
    stmia r0!, {r2, r3}
    and r12, r12, #3
    ldrh r2, [r1, #-8]
    strh r12, [r0]
    and r2, r2, #1
    strh r2, [r0, #2]
    ldmia sp!, {r4}
    bx lr
}
