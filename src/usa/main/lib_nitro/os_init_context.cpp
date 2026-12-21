// OS_InitContext: an asm function in the SDK sources (tools/NitroSDK/libraries/os/src/os_context.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02093820_usa_asm(void) {
    add r1, r1, #4
    str r1, [r0, #0x40]
    str r2, [r0, #0x44]
    sub r2, r2, #0x40
    tst r2, #4
    bne @0209383c
    b @02093840
@0209383c:
    sub r2, r2, #4
@02093840:
    str r2, [r0, #0x38]
    ands r1, r1, #1
    bne @02093850
    b @02093854
@02093850:
    mov r1, #0x3f
@02093854:
    beq @0209385c
    b @02093860
@0209385c:
    mov r1, #0x1f
@02093860:
    str r1, [r0]
    mov r1, #0
    str r1, [r0, #4]
    str r1, [r0, #8]
    str r1, [r0, #0xc]
    str r1, [r0, #0x10]
    str r1, [r0, #0x14]
    str r1, [r0, #0x18]
    str r1, [r0, #0x1c]
    str r1, [r0, #0x20]
    str r1, [r0, #0x24]
    str r1, [r0, #0x28]
    str r1, [r0, #0x2c]
    str r1, [r0, #0x30]
    str r1, [r0, #0x34]
    str r1, [r0, #0x3c]
    bx lr
}
