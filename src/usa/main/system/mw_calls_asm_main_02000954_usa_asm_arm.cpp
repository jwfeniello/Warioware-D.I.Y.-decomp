// INITi_CpuClear32: an asm function in the SDK sources (tools/NitroSDK/libraries/init/src/crt0.c),
// transcribed from the retail code.
extern "C" {
}

// Fills r2 bytes at r1 with the word r0.
extern "C" asm void main_02000954_usa_asm(void) {
    add r12, r1, r2
@02000958:
    cmp r1, r12
    blt @02000964
    b @02000968
@02000964:
    stmia r1!, {r0}
@02000968:
    blt @02000958
    bx lr
}
