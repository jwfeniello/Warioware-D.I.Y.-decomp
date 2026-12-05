// RtcWaitBusy: an asm function in the SDK sources (tools/NitroSDK/libraries/rtc/src/external.c),
// transcribed from the retail code.
extern "C" {
extern unsigned char target_021d6704[];
}

extern "C" asm void main_0209ccf0_usa_asm(void) {
    ldr r12, =target_021d6704
@0209ccf4:
    ldr r0, [r12]
    cmp r0, #1
    beq @0209ccf4
    bx lr
}
