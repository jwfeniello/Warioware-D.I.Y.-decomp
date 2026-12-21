// MIi_CpuCopy16: an asm function in the SDK sources
// (tools/NitroSDK/libraries/mi/src/mi_memory.c), transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020954f0_usa_asm(void) {
    mov r12, #0
@020954f4:
    cmp r12, r2
    blt @02095500
    b @02095504
@02095500:
    ldrh r3, [r0, r12]
@02095504:
    blt @0209550c
    b @02095510
@0209550c:
    strh r3, [r1, r12]
@02095510:
    blt @02095518
    b @0209551c
@02095518:
    add r12, r12, #2
@0209551c:
    blt @020954f4
    bx lr
}
