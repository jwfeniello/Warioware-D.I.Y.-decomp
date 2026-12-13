// CodeWarrior runtime library routine _ll_mod, transcribed from the retail code.
extern "C" {
void target_020b3f68(void);
}

extern "C" asm void main_020b3d40_usa_runtime_ll_mod(void) {
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #1
    b @020b3d60
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
@020b3d60:
    orrs r5, r3, r2
    bne @020b3d70
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
@020b3d70:
    mov r5, r0, lsr #0x1f
    add r5, r5, r1
    mov r6, r2, lsr #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne @020b3da4
    mov r1, r2
    bl target_020b3f68
    ands r4, r4, #1
    movne r0, r1
    mov r1, r0, asr #0x1f
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
@020b3da4:
    cmp r1, #0
    bge @020b3db4
    rsbs r0, r0, #0
    rsc r1, r1, #0
@020b3db4:
    cmp r3, #0
    bge @020b3dc4
    rsbs r2, r2, #0
    rsc r3, r3, #0
@020b3dc4:
    orrs r5, r1, r0
    beq @020b3ee8
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi @020b3df0
@020b3ddc:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl @020b3ddc
    add r6, r6, r5
@020b3df0:
    cmp r1, #0
    blt @020b3e10
@020b3df8:
    cmp r6, #1
    beq @020b3e10
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl @020b3df8
@020b3e10:
    mov r7, #0
    mov r12, #0
    mov r11, #0
    b @020b3e38
@020b3e20:
    orr r12, r12, #1
    subs r6, r6, #1
    beq @020b3e90
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
@020b3e38:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0
    bge @020b3e20
@020b3e54:
    subs r6, r6, #1
    beq @020b3e88
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0
    bge @020b3e20
    b @020b3e54
@020b3e88:
    adds r0, r0, r2
    adc r1, r1, r3
@020b3e90:
    ands r7, r4, #1
    moveq r0, r12
    moveq r1, r11
    beq @020b3ec8
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge @020b3eec
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b @020b3ec8
    mov r0, r1, lsr r7
    mov r1, #0
@020b3ec8:
    cmp r4, #0
    blt @020b3ed8
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
@020b3ed8:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
@020b3ee8:
    mov r0, #0
@020b3eec:
    mov r1, #0
    cmp r4, #0
    blt @020b3ed8
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
}
