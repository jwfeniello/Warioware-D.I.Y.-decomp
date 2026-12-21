// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02094b6c_usa_asm(void) {
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
