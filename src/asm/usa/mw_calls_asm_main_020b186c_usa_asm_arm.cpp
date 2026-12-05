// Not a function: an epilogue tail that the symbol list splits off from the
// preceding compiled function. It has no C form, so it is transcribed
// from the retail code.
extern "C" {
}

extern "C" asm void main_020b186c_usa_asm(void) {
    add sp, r11, #0x18
    ldmfd sp!, {r3, r4, r11, pc}
}
