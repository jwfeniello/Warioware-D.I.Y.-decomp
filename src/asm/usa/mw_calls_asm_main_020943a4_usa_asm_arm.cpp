// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_02000000[];
extern unsigned char target_021d4904[];
void target_02094428(void);
}

extern "C" asm void main_020943a4_usa_asm(void) {
    ldr r12, =target_021d4904
    ldr r12, [r12]
    cmp r12, #0
    bne @020943b8
    b @020943bc
@020943b8:
    mov lr, pc
@020943bc:
    bne @020943c4
    b @020943c8
@020943c4:
    bx r12
@020943c8:
    ldr r12, =target_02000000
    stmdb r12!, {r0, r1, r2, r3, sp, lr}
    and r0, sp, #1
    mov sp, r12
    mrs r1, cpsr
    and r1, r1, #0x1f
    teq r1, #0x17
    bne @020943f0
    bl target_02094428
    b @020943fc
@020943f0:
    teq r1, #0x1b
    bne @020943fc
    bl target_02094428
@020943fc:
    ldr r12, =target_021d4904
    ldr r12, [r12]
    cmp r12, #0
@02094408:
    beq @02094408
@0209440c:
    mov r0, r0
    b @0209440c
    ldmfd sp!, {r0, r1, r2, r3, r12, lr}
    mov sp, r12
    bx lr
}
