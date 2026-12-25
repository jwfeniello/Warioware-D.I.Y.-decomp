// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02084240_usa_asm(void) {
    ldrh r2, [r0]
    ldrh r3, [r0, #-2]
    orr r1, r3, r2, lsl #16
    ldrh r2, [r0, #-4]
    ldrh r3, [r0, #-6]
    orr r0, r3, r2, lsl #16
    bx lr
}
