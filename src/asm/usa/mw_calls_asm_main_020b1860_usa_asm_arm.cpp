// Not a function: a C++ exception landing pad that the symbol list splits off from the
// preceding compiled function. It has no C form, so it is transcribed
// from the retail code.
extern "C" {
void target_020b5a2c(void);
}

extern "C" asm void main_020b1860_usa_asm(void) {
    add r0, r11, #0
    bl target_020b5a2c
@020b1868:
    b @020b1868
}
