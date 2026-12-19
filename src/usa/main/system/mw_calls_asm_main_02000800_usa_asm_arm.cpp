// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_01ffdedc[];
extern unsigned char target_02000b9c[];
extern unsigned char target_02000c50[];
extern unsigned char target_027e0000[];
extern unsigned char target_027fff9c[];
void target_02000954(void);
void target_02000970(void);
void target_02000a1c(void);
void target_02000ab0(void);
void target_0200115c(void);
void target_020b48b4(void);
void target_020b5ea4(void);
}

// The program's entry point. Sets up the MPU, the stacks and the memory,
// unpacks the rest of the program (main_02000970) and moves its ITCM and DTCM
// parts to their places (main_02000a1c), clears the uninitialised data, installs
// the interrupt handler, makes the main heap (InitSystemAndHeap), runs the
// static constructors and jumps to main, which returns to the reset vector.
extern "C" asm void main_02000800_usa_asm(void) {
    mov r12, #0x4000000
    str r12, [r12, #0x208]
@02000808:
    ldrh r0, [r12, #6]
    cmp r0, #0
    bne @02000808
    bl target_02000ab0
    mov r0, #0x13
    msr cpsr_c, r0
    ldr r0, =target_027e0000
    add r0, r0, #0x3fc0
    mov sp, r0
    mov r0, #0x12
    msr cpsr_c, r0
    ldr r0, =target_027e0000
    add r0, r0, #0x3fc0
    sub r0, r0, #0x40
    sub sp, r0, #4
    tst sp, #4
    beq @02000850
    b @02000854
@02000850:
    sub sp, sp, #4
@02000854:
    ldr r1, =0x800
    sub r1, r0, r1
    mov r0, #0x1f
    msr cpsr_fsxc, r0
    sub sp, r1, #4
    mov r0, #0
    ldr r1, =target_027e0000
    mov r2, #0x4000
    bl target_02000954
    mov r0, #0
    ldr r1, =0x5000000
    mov r2, #0x400
    bl target_02000954
    mov r0, #0x200
    ldr r1, =0x7000000
    mov r2, #0x400
    bl target_02000954
    ldr r1, =target_02000b9c
    ldr r0, [r1, #0x14]
    bl target_02000970
    bl target_02000a1c
    ldr r0, =target_02000b9c
    ldr r1, [r0, #0xc]
    ldr r2, [r0, #0x10]
    mov r3, r1
    mov r0, #0
@020008bc:
    cmp r1, r2
    blo @020008c8
    b @020008cc
@020008c8:
    str r0, [r1], #4
@020008cc:
    blo @020008bc
    bic r1, r3, #0x1f
@020008d4:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r1, c7, c5, 1
    mcr p15, 0, r1, c7, c14, 1
    add r1, r1, #0x20
    cmp r1, r2
    blt @020008d4
    ldr r1, =target_027fff9c
    str r0, [r1]
    ldr r1, =target_027e0000
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    ldr r0, =target_01ffdedc
    str r0, [r1]
    bl target_020b48b4
    bl target_0200115c
    bl target_020b5ea4
    ldr r1, =target_02000c50
    ldr lr, =0xffff0000
    tst sp, #4
    bne @02000928
    b @0200092c
@02000928:
    sub sp, sp, #4
@0200092c:
    bx r1
}
