// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x05 (VBlankIntrWait): waits for the next VBlank interrupt.
extern "C" asm void main_020001cc_usa_asm(void) {
    mov r2, #0
    swi 5
    bx lr
}
