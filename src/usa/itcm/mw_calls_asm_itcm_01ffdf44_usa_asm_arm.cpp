// Hand-written assembly routine, transcribed from the retail code.
//
// The NitroSDK OS_IrqHandler_ThreadSwitch (os_irqHandler.c), kept in ITCM:
// after an interrupt it wakes the threads waiting in OSi_IrqThreadQueue,
// and if a reschedule is due switches to the highest priority ready thread,
// saving the current thread's registers and coprocessor (divider and square
// root) state and restoring the new thread's.
extern "C" {
extern unsigned char target_0209a660[];  // CP_SaveContext
extern unsigned char target_0209a6a0[];  // CPi_RestoreContext
extern unsigned char target_021d4680[];  // OSi_ThreadInfo
extern unsigned char target_027e0060[];  // OSi_IrqThreadQueue (DTCM)
}

// See the top of this file.
extern "C" asm void itcm_01ffdf44_usa_asm(void) {
    ldr r12, =target_027e0060
    mov r3, #0
    ldr r12, [r12]
    mov r2, #1
    cmp r12, #0
    beq @01ffdf94
@01ffdf5c:
    str r2, [r12, #0x64]
    str r3, [r12, #0x78]
    str r3, [r12, #0x7c]
    ldr r0, [r12, #0x80]
    str r3, [r12, #0x80]
    mov r12, r0
    cmp r12, #0
    bne @01ffdf5c
    ldr r12, =target_027e0060
    str r3, [r12]
    str r3, [r12, #4]
    ldr r12, =target_021d4680
    mov r1, #1
    strh r1, [r12]
@01ffdf94:
    ldr r12, =target_021d4680
    ldrh r1, [r12]
    cmp r1, #0
    beq @01ffdfa8
    b @01ffdfac
@01ffdfa8:
    ldr pc, [sp], #4
@01ffdfac:
    mov r1, #0
    strh r1, [r12]
    mov r3, #0xd2
    msr cpsr_c, r3
    add r2, r12, #8
    ldr r1, [r2]
@01ffdfc4:
    cmp r1, #0
    bne @01ffdfd0
    b @01ffdfd4
@01ffdfd0:
    ldrh r0, [r1, #0x64]
@01ffdfd4:
    bne @01ffdfdc
    b @01ffdfe0
@01ffdfdc:
    cmp r0, #1
@01ffdfe0:
    bne @01ffdfe8
    b @01ffdfec
@01ffdfe8:
    ldr r1, [r1, #0x68]
@01ffdfec:
    bne @01ffdfc4
    cmp r1, #0
    bne @01ffe004
@01ffdff8:
    mov r3, #0x92
    msr cpsr_c, r3
    ldr pc, [sp], #4
@01ffe004:
    ldr r0, [r12, #4]
    cmp r1, r0
    beq @01ffdff8
    ldr r3, [r12, #0xc]
    cmp r3, #0
    beq @01ffe02c
    stmfd sp!, {r0, r1, r12}
    mov lr, pc
    bx r3
    ldmfd sp!, {r0, r1, r12}
@01ffe02c:
    str r1, [r12, #4]
    mrs r2, spsr
    str r2, [r0, #0]!
    stmfd sp!, {r0, r1}
    add r0, r0, #0
    add r0, r0, #0x48
    ldr r1, =target_0209a660
    blx r1
    ldmfd sp!, {r0, r1}
    ldmib sp!, {r2, r3}
    stmib r0!, {r2, r3}
    ldmib sp!, {r2, r3, r12, lr}
    stmib r0!, {r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, sp, lr} ^
    stmib r0!, {lr}
    mov r3, #0xd3
    msr cpsr_c, r3
    stmib r0!, {sp}
    stmdb sp!, {r1}
    add r0, r1, #0
    add r0, r0, #0x48
    ldr r1, =target_0209a6a0
    blx r1
    ldmia sp!, {r1}
    ldr sp, [r1, #0x44]
    mov r3, #0xd2
    msr cpsr_c, r3
    ldr r2, [r1, #0]!
    msr spsr_fc, r2
    ldr lr, [r1, #0x40]
    ldmib r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, sp, lr} ^
    mov r0, r0
    stmda sp!, {r0, r1, r2, r3, r12, lr}
    ldmia sp!, {pc}
}
