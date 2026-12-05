// OSi_GetAndDisplayContext: an asm function in the SDK sources (tools/NitroSDK/libraries/os/src/os_exception.c),
// transcribed from the retail code.
extern "C" {
void target_0209443c(void);
void target_020944cc(void);
}

extern "C" asm void main_02094428_usa_asm(void) {
    stmfd sp!, {r0, lr}
    bl target_0209443c
    bl target_020944cc
    ldmfd sp!, {r0, lr}
    bx lr
}
