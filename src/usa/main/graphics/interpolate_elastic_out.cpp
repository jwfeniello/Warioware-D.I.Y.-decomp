// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
void target_020b0000(void);
void target_020b0174(void);
void target_020b1fd4(void);
void target_020b22ec(void);
void target_020b2544(void);
void target_020b2e10(void);
void target_020b3424(void);
void target_020b37dc(void);
void target_020b3860(void);
void target_020b3894(void);
void target_020b38dc(void);
void target_020b3ac8(void);
void target_020b4370(void);
}

// InterpolateElasticOut, motion curve 9 (MOTION_CURVE_ELASTIC): maps r0 (time)
// in [r1, r2] onto [r3, stack], computed in floating point; returns r3's
// stack partner, the last value, once the end is reached. It multiplies a
// power of 2 (of -10 * progress) by a sine, so it is probably the curve that
// shoots past the end and swings until it settles.
extern "C" asm void main_0200c734_usa_asm(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    mov r5, r0
    cmp r5, r2
    mov r4, r1
    mov r10, r3
    ldreq r0, [sp, #0x20]
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, pc}
    sub r0, r2, r4
    bl target_020b3894
    ldr r1, [sp, #0x20]
    mov r8, r0
    sub r0, r1, r10
    bl target_020b3894
    mov r7, r0
    sub r0, r5, r4
    bl target_020b3894
    mov r4, r0
    mov r1, #0x3e800000
    ldr r5, =0x3e99999a
    mov r0, r8
    bl target_020b38dc
    mov r1, r5
    mov r6, r0
    bl target_020b38dc
    mov r5, r0
    mov r0, r4
    mov r1, r8
    bl target_020b3424
    mov r9, r0
    ldr r0, =0xc1200000
    mov r1, r9
    bl target_020b38dc
    bl target_020b37dc
    mov r2, r0
    mov r3, r1
    mov r0, #0
    mov r1, #0x40000000
    bl target_020b0174
    mov r4, r0
    mov r0, r9
    mov r9, r1
    mov r1, r8
    bl target_020b38dc
    mov r1, r5
    bl target_020b3ac8
    bl target_020b37dc
    mov r2, r0
    mov r3, r1
    ldr r0, =0xfc8b007a
    ldr r1, =0x401921fa
    bl target_020b2544
    mov r5, r0
    mov r0, r6
    mov r6, r1
    bl target_020b37dc
    mov r2, r0
    mov r3, r1
    mov r0, r5
    mov r1, r6
    bl target_020b4370
    bl target_020b0000
    mov r6, r0
    mov r0, r7
    mov r8, r1
    bl target_020b37dc
    mov r5, r0
    mov r0, r7
    mov r7, r1
    bl target_020b37dc
    mov r2, r4
    mov r3, r9
    bl target_020b2544
    mov r2, r6
    mov r3, r8
    bl target_020b2544
    mov r2, r0
    mov r0, r5
    mov r3, r1
    mov r1, r7
    bl target_020b1fd4
    bl target_020b22ec
    mov r4, r0
    mov r0, r10
    bl target_020b3894
    mov r1, r0
    mov r0, r4
    bl target_020b2e10
    bl target_020b3860
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, pc}
}
