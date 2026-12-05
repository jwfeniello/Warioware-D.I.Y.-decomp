// CPi_RestoreContext: an asm function in the SDK sources (tools/NitroSDK/libraries/cp/src/cp_context.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_0209a6a0_usa_asm(void) {
    stmdb sp!, {r4}
    ldr r1, =0x4000290
    ldmia r0, {r2, r3, r4, r12}
    stmia r1, {r2, r3, r4, r12}
    ldrh r2, [r0, #0x18]
    ldrh r3, [r0, #0x1a]
    strh r2, [r1, #-0x10]
    strh r3, [r1, #0x20]
    add r0, r0, #0x10
    add r1, r1, #0x28
    ldmia r0, {r2, r3}
    stmia r1, {r2, r3}
    ldmia sp!, {r4}
    bx lr
}
