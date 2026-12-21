// Hand-written assembly routine, transcribed from the retail code.
//
// The NitroSDK interrupt handler, OS_IrqHandler (os_irqHandler.c), kept in
// ITCM. If IME is on, it takes the lowest-numbered pending and enabled
// interrupt in IE & IF, acknowledges it in IF, and jumps to its entry in the
// DTCM interrupt table with the return address set to the thread switch.
extern "C" {
extern unsigned char target_01ffdf44[];  // OS_IrqHandler_ThreadSwitch
extern unsigned char target_027e0000[];  // OS_IRQTable (DTCM)
}

// See the top of this file.
extern "C" asm void itcm_01ffdedc_usa_asm(void) {
    stmdb sp!, {lr}
    mov r12, #0x4000000
    add r12, r12, #0x210
    ldr r1, [r12, #-8]
    cmp r1, #0
    beq @01ffdef8
    b @01ffdefc
@01ffdef8:
    ldmia sp!, {pc}
@01ffdefc:
    ldmia r12, {r1, r2}
    ands r1, r1, r2
    beq @01ffdf0c
    b @01ffdf10
@01ffdf0c:
    ldmia sp!, {pc}
@01ffdf10:
    mov r3, #0x80000000
@01ffdf14:
    clz r0, r1
    bics r1, r1, r3, lsr r0
    bne @01ffdf14
    mov r1, r3, lsr r0
    str r1, [r12, #4]
    rsbs r0, r0, #0x1f
    ldr r1, =target_027e0000
    ldr r0, [r1, r0, lsl #2]
    ldr lr, =target_01ffdf44
    bx r0
}
