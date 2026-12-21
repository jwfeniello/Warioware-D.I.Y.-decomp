// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

// Unpacks a program part in place: r0 is its end, where two words give the
// packed length and how much longer the part gets. The LZ data is read from the
// end to the start. Then writes the result back from the data cache and drops the
// instruction cache over it. Nothing when r0 is 0.
extern "C" asm void main_02000970_usa_asm(void) {
    cmp r0, #0
    beq @02000a18
    stmfd sp!, {r4, r5, r6, r7}
    ldmdb r0, {r1, r2}
    add r2, r0, r2
    sub r3, r0, r1, lsr #24
    bic r1, r1, #0xff000000
    sub r1, r0, r1
    mov r4, r2
@02000994:
    cmp r3, r1
    ble @020009f4
    ldrb r5, [r3, #-1]!
    mov r6, #8
@020009a4:
    subs r6, r6, #1
    blt @02000994
    tst r5, #0x80
    bne @020009c0
    ldrb r0, [r3, #-1]!
    strb r0, [r2, #-1]!
    b @020009e8
@020009c0:
    ldrb r12, [r3, #-1]!
    ldrb r7, [r3, #-1]!
    orr r7, r7, r12, lsl #8
    bic r7, r7, #0xf000
    add r7, r7, #2
    add r12, r12, #0x20
@020009d8:
    ldrb r0, [r2, r7]
    strb r0, [r2, #-1]!
    subs r12, r12, #0x10
    bge @020009d8
@020009e8:
    cmp r3, r1
    mov r5, r5, lsl #1
    bgt @020009a4
@020009f4:
    mov r0, #0
    bic r3, r1, #0x1f
@020009fc:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r3, c7, c5, 1
    mcr p15, 0, r3, c7, c14, 1
    add r3, r3, #0x20
    cmp r3, r4
    blt @020009fc
    ldmfd sp!, {r4, r5, r6, r7}
@02000a18:
    bx lr
}
