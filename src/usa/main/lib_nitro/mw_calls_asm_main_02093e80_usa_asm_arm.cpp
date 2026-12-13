// OSi_WaitVCount0: an asm function in the SDK sources (tools/NitroSDK/libraries/os/src/os_init.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02093e80_usa_asm(void) {
    mov r12, #0x4000000
    ldr r1, [r12, #0x208]
    str r12, [r12, #0x208]
@02093e8c:
    ldrh r0, [r12, #6]
    cmp r0, #0
    bne @02093e8c
    str r1, [r12, #0x208]
    bx lr
}
