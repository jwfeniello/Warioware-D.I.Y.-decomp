// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02094bac_usa_asm(void) {
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}
