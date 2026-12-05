// WcmCountBits: an asm function in the SDK sources (tools/NitroWiFi/libraries/wcm/src/system.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02085cb8_usa_asm(void) {
    mov r1, r0
    mov r0, #0
    mov r3, #1
@02085cc4:
    clz r2, r1
    rsbs r2, r2, #0x1f
    blo @02085cd4
    b @02085cd8
@02085cd4:
    bx lr
@02085cd8:
    bic r1, r1, r3, lsl r2
    add r0, r0, #1
    b @02085cc4
}
