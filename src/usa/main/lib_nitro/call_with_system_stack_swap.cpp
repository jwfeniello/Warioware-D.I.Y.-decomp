// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_0209451c[];
extern unsigned char target_021d4904[];
extern unsigned char target_021d4908[];
extern unsigned char target_021d490c[];
extern unsigned char target_021d4930[];
void target_020942f0(void);
void target_02094300(void);
}

extern "C" asm void main_020944cc_usa_asm(void) {
    stmfd sp!, {r3, lr}
    ldr r0, =target_021d4904
    ldr r0, [r0, #8]
    cmp r0, #0
    ldmeqfd sp!, {r3, pc}
    mrs r2, cpsr
    mov r0, sp
    ldr r1, =0x9f
    msr cpsr_fsxc, r1
    mov r1, sp
    mov sp, r0
    stmfd sp!, {r1, r2}
    bl target_020942f0
    ldr r0, =target_021d4930
    ldr r1, =target_021d4908
    ldr r1, [r1]
    ldr r12, =target_021d490c
    ldr r12, [r12]
    ldr lr, =target_0209451c
    bx r12
    bl target_02094300
    ldmfd sp!, {r1, r2}
    mov sp, r1
    msr cpsr_fsxc, r2
    ldmfd sp!, {r3, pc}
}
