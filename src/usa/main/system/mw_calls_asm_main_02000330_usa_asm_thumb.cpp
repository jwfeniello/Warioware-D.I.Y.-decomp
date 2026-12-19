// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x0E (GetCRC16): continues a CRC-16 over some bytes.
extern "C" asm void main_02000330_usa_asm(void) {
    swi 0xe
    bx lr
}
