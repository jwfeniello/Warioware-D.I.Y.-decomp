// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020956d8_usa_asm(void) {
    cmp r2, #0
    beq @020956e4
    b @020956e8
@020956e4:
    bx lr
@020956e8:
    tst r1, #1
    beq @02095740
    ldrh r12, [r1, #-1]
    and r12, r12, #0xff
    tst r0, #1
    bne @02095704
    b @02095708
@02095704:
    ldrh r3, [r0, #-1]
@02095708:
    bne @02095710
    b @02095714
@02095710:
    mov r3, r3, lsr #8
@02095714:
    beq @0209571c
    b @02095720
@0209571c:
    ldrh r3, [r0]
@02095720:
    orr r3, r12, r3, lsl #8
    strh r3, [r1, #-1]
    add r0, r0, #1
    add r1, r1, #1
    subs r2, r2, #1
    beq @0209573c
    b @02095740
@0209573c:
    bx lr
@02095740:
    eor r12, r1, r0
    tst r12, #1
    beq @0209579c
    bic r0, r0, #1
    ldrh r12, [r0], #2
    mov r3, r12, lsr #8
    subs r2, r2, #2
    blo @02095778
@02095760:
    ldrh r12, [r0], #2
    orr r12, r3, r12, lsl #8
    strh r12, [r1], #2
    mov r3, r12, lsr #0x10
    subs r2, r2, #2
    bhs @02095760
@02095778:
    tst r2, #1
    beq @02095784
    b @02095788
@02095784:
    bx lr
@02095788:
    ldrh r12, [r1]
    and r12, r12, #0xff00
    orr r12, r12, r3
    strh r12, [r1]
    bx lr
@0209579c:
    tst r12, #2
    beq @020957c8
    bics r3, r2, #1
    beq @0209582c
    sub r2, r2, r3
    add r12, r3, r1
@020957b4:
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    cmp r1, r12
    blo @020957b4
    b @0209582c
@020957c8:
    cmp r2, #2
    blo @0209582c
    tst r1, #2
    beq @020957f0
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    subs r2, r2, #2
    beq @020957ec
    b @020957f0
@020957ec:
    bx lr
@020957f0:
    bics r3, r2, #3
    beq @02095810
    sub r2, r2, r3
    add r12, r3, r1
@02095800:
    ldr r3, [r0], #4
    str r3, [r1], #4
    cmp r1, r12
    blo @02095800
@02095810:
    tst r2, #2
    bne @0209581c
    b @02095820
@0209581c:
    ldrh r3, [r0], #2
@02095820:
    bne @02095828
    b @0209582c
@02095828:
    strh r3, [r1], #2
@0209582c:
    tst r2, #1
    beq @02095838
    b @0209583c
@02095838:
    bx lr
@0209583c:
    ldrh r2, [r1]
    ldrh r0, [r0]
    and r2, r2, #0xff00
    and r0, r0, #0xff
    orr r0, r2, r0
    strh r0, [r1]
    bx lr
}
