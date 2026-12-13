// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_0209561c_usa_asm(void) {
    cmp r2, #0
    beq @02095628
    b @0209562c
@02095628:
    bx lr
@0209562c:
    tst r0, #1
    beq @02095658
    ldrh r12, [r0, #-1]
    and r12, r12, #0xff
    orr r3, r12, r1, lsl #8
    strh r3, [r0, #-1]
    add r0, r0, #1
    subs r2, r2, #1
    beq @02095654
    b @02095658
@02095654:
    bx lr
@02095658:
    cmp r2, #2
    blo @020956b0
    orr r1, r1, r1, lsl #8
    tst r0, #2
    beq @02095680
    strh r1, [r0], #2
    subs r2, r2, #2
    beq @0209567c
    b @02095680
@0209567c:
    bx lr
@02095680:
    orr r1, r1, r1, lsl #16
    bics r3, r2, #3
    beq @020956a0
    sub r2, r2, r3
    add r12, r3, r0
@02095694:
    str r1, [r0], #4
    cmp r0, r12
    blo @02095694
@020956a0:
    tst r2, #2
    bne @020956ac
    b @020956b0
@020956ac:
    strh r1, [r0], #2
@020956b0:
    tst r2, #1
    beq @020956bc
    b @020956c0
@020956bc:
    bx lr
@020956c0:
    ldrh r3, [r0]
    and r3, r3, #0xff00
    and r1, r1, #0xff
    orr r1, r1, r3
    strh r1, [r0]
    bx lr
}
