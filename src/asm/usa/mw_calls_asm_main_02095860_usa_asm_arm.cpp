// MI_UncompressLZ8: an asm function in the SDK sources (tools/NitroSDK/libraries/mi/src/mi_uncompress.c),
// transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_02095860_usa_asm(void) {
    stmfd sp!, {r4, r5, r6, r7, lr}
    ldr r5, [r0], #4
    mov r2, r5, lsr #8
    mov r7, #0
    tst r5, #0xf
    bne @0209587c
    b @02095880
@0209587c:
    mov r7, #1
@02095880:
    cmp r2, #0
    ble @02095958
    ldrb lr, [r0], #1
    mov r4, #8
@02095890:
    subs r4, r4, #1
    blt @02095880
    tst lr, #0x80
    bne @020958b4
    ldrb r6, [r0], #1
    swpb r6, r6, [r1]
    add r1, r1, #1
    sub r2, r2, #1
    b @02095940
@020958b4:
    ldrb r5, [r0]
    cmp r7, #0
    beq @020958c4
    b @020958c8
@020958c4:
    mov r6, #3
@020958c8:
    beq @0209590c
    tst r5, #0xe0
    bne @020958d8
    b @020958dc
@020958d8:
    mov r6, #1
@020958dc:
    bne @0209590c
    add r0, r0, #1
    and r6, r5, #0xf
    mov r6, r6, lsl #4
    tst r5, #0x10
    beq @02095904
    mov r6, r6, lsl #8
    ldrb r5, [r0], #1
    add r6, r6, r5, lsl #4
    add r6, r6, #0x100
@02095904:
    add r6, r6, #0x11
    ldrb r5, [r0]
@0209590c:
    add r3, r6, r5, asr #4
    add r0, r0, #1
    and r5, r5, #0xf
    mov r12, r5, lsl #8
    ldrb r6, [r0], #1
    orr r5, r6, r12
    add r12, r5, #1
    sub r2, r2, r3
@0209592c:
    ldrb r5, [r1, -r12]
    swpb r5, r5, [r1]
    add r1, r1, #1
    subs r3, r3, #1
    bgt @0209592c
@02095940:
    cmp r2, #0
    bgt @0209594c
    b @02095950
@0209594c:
    mov lr, lr, lsl #1
@02095950:
    bgt @02095890
    b @02095880
@02095958:
    ldmfd sp!, {r4, r5, r6, r7, lr}
    bx lr
}
