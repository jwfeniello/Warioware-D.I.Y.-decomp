// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// BIOS call 0x13 (HuffUnCompReadByCallback): unpacks Huffman data that
// callbacks read.
extern "C" asm void main_02000242_usa_asm(void) {
    swi 0x13
    bx lr
}
