// CodeWarrior runtime library routine, transcribed from the retail code.
extern "C" {
void target_020b1ab8(void);
}

extern "C" asm void main_020b1eac_usa_asm(void) {
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr lr, [sp, #0x10]
    ldrb r12, [sp, #8]
    str lr, [sp]
    strb r12, [sp, #4]
    bl target_020b1ab8
    add sp, sp, #0xc
    ldmia sp!, {pc}
}
