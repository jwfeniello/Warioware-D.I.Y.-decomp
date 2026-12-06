// Not a function: an epilogue tail that the symbol list splits off from the
// preceding compiled function. It has no C form, so it is transcribed
// from the retail code.
extern "C" {
}

extern "C" asm void main_020ab20c_usa_asm(void) {
    add sp, sp, #0x10
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
}
