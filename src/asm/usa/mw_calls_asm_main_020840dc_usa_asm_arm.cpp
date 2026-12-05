// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
void target_02083ca4(void);
void target_02083f84(void);
void target_0209561c(void);
}

extern "C" asm void main_020840dc_usa_asm(void) {
    stmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, lr}
    mov r9, r1
    mov r8, r2
    mov r10, r0
    mov r0, r9
    mov r1, r8
    bl target_02083ca4
    mov r11, r0
    cmp r8, r11, lsl #1
    mov r0, r11, lsl #1
    ble @0208411c
    sub r1, r8, r0
    add r0, r10, r0, lsl #1
    mov r2, r1, lsl #1
    mov r1, #0
    bl target_0209561c
@0208411c:
    cmp r11, #0
    mov r4, #0
    ble @02084170
    mov r5, r4
    sub r2, r8, #1
@02084130:
    cmp r5, r8
    bge @02084170
    mov r0, r4, lsl #1
    ldrh r3, [r9, r0]
    mov r0, r5, lsl #1
    cmp r5, r2
    mul r1, r3, r3
    strh r1, [r10, r0]
    beq @02084170
    add r4, r4, #1
    mov r1, r1, lsr #0x10
    add r0, r10, r0
    strh r1, [r0, #2]
    cmp r4, r11
    add r5, r5, #2
    blt @02084130
@02084170:
    mov r6, #0
    cmp r11, #0
    ldmlefd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
@0208417c:
    mov r0, r6, lsl #1
    add r4, r6, #1
    str r0, [sp]
    b @020841ec
@0208418c:
    mov r0, r4, lsl #1
    ldrh r1, [r9, r0]
    ldr r0, [sp]
    ldrh r0, [r9, r0]
    mul r7, r1, r0
    ldr r0, =0x7fff8000
    cmp r7, r0
    mov r0, r10
    bhi @020841c4
    mov r2, r5
    mov r3, r8
    mov r1, r7, lsl #1
    bl target_02083f84
    b @020841e8
@020841c4:
    mov r1, r7
    mov r2, r5
    mov r3, r8
    bl target_02083f84
    mov r1, r7
    mov r2, r5
    mov r0, r10
    mov r3, r8
    bl target_02083f84
@020841e8:
    add r4, r4, #1
@020841ec:
    cmp r4, r11
    addlt r5, r6, r4
    cmplt r5, r8
    blt @0208418c
    add r6, r6, #1
    cmp r6, r11
    blt @0208417c
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
}
