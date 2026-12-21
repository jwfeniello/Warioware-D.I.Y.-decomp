// CodeWarrior runtime library routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b48cc_usa_asm(void) {
    str lr, [sp, #-4]!
    mov r1, #0
    mov r0, #7
    swi 0x123456
    ldr pc, [sp], #4
}
