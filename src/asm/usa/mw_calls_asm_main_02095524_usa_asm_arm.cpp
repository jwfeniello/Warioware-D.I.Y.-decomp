// INITi_CpuClear32: an asm function in the SDK sources (tools/NitroSDK/libraries/init/src/crt0.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02095524_usa_asm(void) {
    add r12, r1, r2
@02095528:
    cmp r1, r12
    blt @02095534
    b @02095538
@02095534:
    stmia r1!, {r0}
@02095538:
    blt @02095528
    bx lr
}
