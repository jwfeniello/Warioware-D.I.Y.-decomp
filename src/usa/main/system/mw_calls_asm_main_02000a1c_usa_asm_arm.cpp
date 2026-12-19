// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_02000b9c[];
void target_02000aac(void);
}

// Copies the program parts that run elsewhere (the ITCM and DTCM parts) from
// behind the main program to their addresses, by the list in the module
// parameters (BuildInfo), clears the uninitialised data after each, and
// ends with AutoloadCallback.
extern "C" asm void main_02000a1c_usa_asm(void) {
    ldr r0, =target_02000b9c
    ldr r1, [r0]
    ldr r2, [r0, #4]
    ldr r3, [r0, #8]
@02000a2c:
    cmp r1, r2
    beq @02000aa4
    ldr r5, [r1], #4
    ldr r7, [r1], #4
    add r6, r5, r7
    mov r4, r5
@02000a44:
    cmp r4, r6
    bmi @02000a50
    b @02000a54
@02000a50:
    ldr r7, [r3], #4
@02000a54:
    bmi @02000a5c
    b @02000a60
@02000a5c:
    str r7, [r4], #4
@02000a60:
    bmi @02000a44
    ldr r7, [r1], #4
    add r6, r4, r7
    mov r7, #0
@02000a70:
    cmp r4, r6
    blo @02000a7c
    b @02000a80
@02000a7c:
    str r7, [r4], #4
@02000a80:
    blo @02000a70
    bic r4, r5, #0x1f
@02000a88:
    mcr p15, 0, r7, c7, c10, 4
    mcr p15, 0, r4, c7, c5, 1
    mcr p15, 0, r4, c7, c14, 1
    add r4, r4, #0x20
    cmp r4, r6
    blt @02000a88
    b @02000a2c
@02000aa4:
    b target_02000aac
}
