// OS_ReleaseLockID: an asm function in the SDK sources (tools/NitroSDK/libraries/os/src/os_spinLock.c),
// transcribed from the retail code.
extern "C" {
extern unsigned char target_027fffb0[];
}

extern "C" asm void main_02092c74_usa_asm(void) {
    ldr r3, =target_027fffb0
    cmp r0, #0x60
    bpl @02092c84
    b @02092c88
@02092c84:
    add r3, r3, #4
@02092c88:
    bpl @02092c90
    b @02092c94
@02092c90:
    sub r0, r0, #0x60
@02092c94:
    bmi @02092c9c
    b @02092ca0
@02092c9c:
    sub r0, r0, #0x40
@02092ca0:
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
}
