// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x03 (WaitByLoop): waits in a counting loop.
extern "C" asm void main_0200066c_usa_asm(void) {
    swi 3
    bx lr
}
