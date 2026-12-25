// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_0208422c_usa_asm(void) {
    ldrh r1, [r0]
    ldrh r2, [r0, #-2]
    ldrh r3, [r0, #-4]
    orr r0, r3, r2, lsl #16
    bx lr
}
