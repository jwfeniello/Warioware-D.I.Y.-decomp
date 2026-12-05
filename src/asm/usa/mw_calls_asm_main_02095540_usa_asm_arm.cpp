// MIi_CpuCopy32: an asm function in the SDK sources (tools/NitroSDK/libraries/mi/src/mi_memory.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02095540_usa_asm(void) {
    add r12, r1, r2
@02095544:
    cmp r1, r12
    blt @02095550
    b @02095554
@02095550:
    ldmia r0!, {r2}
@02095554:
    blt @0209555c
    b @02095560
@0209555c:
    stmia r1!, {r2}
@02095560:
    blt @02095544
    bx lr
}
