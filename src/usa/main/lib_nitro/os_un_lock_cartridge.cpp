// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_02092b04[];
}

extern "C" asm void main_02092b24_usa_asm(void) {
    ldr r1, =target_02092b04
    bx r1
}
