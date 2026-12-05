// MIi_CpuClear16: an asm function in the SDK sources (tools/NitroSDK/libraries/mi/src/mi_memory.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020954c8_usa_asm(void) {
    mov r3, #0
@020954cc:
    cmp r3, r2
    blt @020954d8
    b @020954dc
@020954d8:
    strh r0, [r1, r3]
@020954dc:
    blt @020954e4
    b @020954e8
@020954e4:
    add r3, r3, #2
@020954e8:
    blt @020954cc
    bx lr
}
