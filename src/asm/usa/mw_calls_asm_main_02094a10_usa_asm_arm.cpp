// OSi_AlarmHandler: an asm function in the SDK sources (tools/NitroSDK/libraries/os/src/os_alarm.c),
// transcribed from the retail code.
extern "C" {
void target_02094a20(void);
}

extern "C" asm void main_02094a10_usa_asm(void) {
    stmfd sp!, {r0, lr}
    bl target_02094a20
    ldmfd sp!, {r0, lr}
    bx lr
}
