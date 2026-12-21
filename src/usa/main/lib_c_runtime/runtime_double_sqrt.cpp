// CodeWarrior runtime library routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_021de1a0[];
}

extern "C" asm void main_020b28a8_usa_asm(void) {
    stmfd sp!, {r4, r5, r6, lr}
    ldr r2, =0x7ff00000
    cmp r1, r2
    bhs @020b29f4
    movs r12, r1, lsr #0x14
    beq @020b29a0
    bic r1, r1, r2
    orr r1, r1, #0x100000
@020b28c8:
    movs r12, r12, asr #1
    bhs @020b28dc
    sub r12, r12, #1
    movs r0, r0, lsl #1
    adc r1, r1, r1
@020b28dc:
    movs r3, r0, lsl #1
    adc r1, r1, r1
    mov r2, #0
    mov r4, #0
    mov lr, #0x200000
@020b28f0:
    add r6, r4, lr
    cmp r6, r1
    addle r4, r6, lr
    suble r1, r1, r6
    addle r2, r2, lr
    movs r3, r3, lsl #1
    adc r1, r1, r1
    movs lr, lr, lsr #1
    bne @020b28f0
    mov r0, #0
    mov r5, #0
    cmp r1, r4
    cmpeq r3, #0x80000000
    blo @020b2938
    subs r3, r3, #0x80000000
    sbc r1, r1, r4
    add r4, r4, #1
    mov r0, #0x80000000
@020b2938:
    movs r3, r3, lsl #1
    adc r1, r1, r1
    mov lr, #0x40000000
@020b2944:
    add r6, r5, lr
    cmp r4, r1
    cmpeq r6, r3
    bhi @020b2964
    add r5, r6, lr
    subs r3, r3, r6
    sbc r1, r1, r4
    add r0, r0, lr
@020b2964:
    movs r3, r3, lsl #1
    adc r1, r1, r1
    movs lr, lr, lsr #1
    bne @020b2944
    orrs r1, r1, r3
    biceq r0, r0, #1
    movs r1, r2, lsr #1
    movs r0, r0, rrx
    adcs r0, r0, #0
    adc r1, r1, #0
    add r1, r1, #0x20000000
    sub r1, r1, #0x100000
    add r1, r1, r12, lsl #20
    ldmfd sp!, {r4, r5, r6, lr}
    bx lr
@020b29a0:
    cmp r1, #0
    bne @020b29d0
    cmp r0, #0
    ldmeqfd sp!, {r4, r5, r6, lr}
    bxeq lr
    mvn r12, #0x13
    clz r5, r0
    movs r0, r0, lsl r5
    sub r12, r12, r5
    mov r1, r0, lsr #0xb
    mov r0, r0, lsl #0x15
    b @020b28c8
@020b29d0:
    clz r2, r1
    movs r1, r1, lsl r2
    rsb r2, r2, #0x2b
    mov r1, r1, lsr #0xb
    orr r1, r1, r0, lsr r2
    rsb r2, r2, #0x20
    mov r0, r0, lsl r2
    rsb r12, r2, #1
    b @020b28c8
@020b29f4:
    tst r1, #0x80000000
    beq @020b2a10
    bics r3, r1, #0x80000000
    cmpeq r0, #0
    ldmeqfd sp!, {r4, r5, r6, lr}
    bxeq lr
    b @020b2a1c
@020b2a10:
    orrs r2, r0, r1, lsl #12
    ldmeqfd sp!, {r4, r5, r6, lr}
    bxeq lr
@020b2a1c:
    ldr r2, =0x7ff80000
    orr r1, r1, r2
    ldr r3, =target_021de1a0
    mov r4, #0x21
    str r4, [r3]
    ldmfd sp!, {r4, r5, r6, lr}
    bx lr
}
