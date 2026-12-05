// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_020bf868[];
extern unsigned char target_020bf8e8[];
extern unsigned char target_020bf9e8[];
extern unsigned char target_020bf9ed[];
extern unsigned char target_020c8104[];
extern unsigned char target_020c810c[];
void target_020a7b3c(void);
void target_020b0f78(void);
void target_020b2a5c(void);
void target_020b30cc(void);
void target_020b3208(void);
void target_020b3330(void);
void target_020b37dc(void);
void target_020b3ac8(void);
}

extern "C" asm void main_020ab820_usa_asm(void) {
    stmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #0xa8
    ldr r4, [sp, #0xd0]
    mov r10, #0
    str r4, [sp, #0xd0]
    str r0, [sp]
    add r6, sp, #0x80
    mov r9, r1
    mov r8, r2
    str r3, [sp, #4]
    mov r4, r10
    str r10, [sp, #0x2c]
    mov r5, #1
    mov r0, #4
@020ab858:
    strh r10, [r6]
    strh r10, [r6, #2]
    strh r10, [r6, #4]
    strh r10, [r6, #6]
    add r6, r6, #8
    subs r0, r0, #1
    bne @020ab858
    mov r0, #0
    str r0, [sp, #0x28]
    strh r10, [r6]
    strh r10, [r6, #2]
    ldr r2, [sp, #0x28]
    ldr r1, [sp, #0xd0]
    strh r10, [r6, #4]
    str r2, [r1]
    mov r1, r2
    mov r0, r8
    str r1, [sp, #0x24]
    str r1, [sp, #0x20]
    str r1, [sp, #0x1c]
    str r1, [sp, #0x18]
    str r1, [sp, #0x10]
    str r1, [sp, #0xc]
    str r1, [sp, #8]
    add r4, r4, #1
    blx r9
    mov r1, r0
    ldr r7, [pc, #3892]
    add r0, sp, #0x4d
    mov r6, #4
@020ab8d0:
    ldrb r3, [r7]
    ldrb r2, [r7, #1]
    add r7, r7, #2
    strb r3, [r0]
    strb r2, [r0, #1]
    add r0, r0, #2
    subs r6, r6, #1
    bne @020ab8d0
    ldrb r3, [r7]
    ldr r2, [pc, #3848]
    strb r3, [r0]
    ldrb r3, [r2, #1]
    ldrb r0, [r2, #2]
    ldrb r6, [r2]
    strb r3, [sp, #0x31]
    strb r0, [sp, #0x32]
    ldrb r3, [r2, #3]
    ldrb r0, [r2, #4]
    strb r6, [sp, #0x30]
    strb r3, [sp, #0x33]
    strb r0, [sp, #0x34]
    b @020ac614
@020ab928:
    cmp r5, #0x100
    bgt @020ab9a0
    bge @020ac0a8
    cmp r5, #0x20
    bgt @020ab984
    bge @020abf7c
    cmp r5, #8
    bgt @020ab978
    cmp r5, #0
    addge pc, pc, r5, lsl #2
    b @020ac614
    b @020ac614
    b @020ab9e4
    b @020abdc8
    b @020ac614
    b @020abe78
    b @020ac614
    b @020ac614
    b @020ac614
    b @020abea0
@020ab978:
    cmp r5, #0x10
    beq @020abf44
    b @020ac614
@020ab984:
    cmp r5, #0x40
    bgt @020ab994
    beq @020ac008
    b @020ac614
@020ab994:
    cmp r5, #0x80
    beq @020ac054
    b @020ac614
@020ab9a0:
    cmp r5, #0x2000
    bgt @020ab9c8
    bge @020abbfc
    cmp r5, #0x200
    bgt @020ab9bc
    beq @020ac108
    b @020ac614
@020ab9bc:
    cmp r5, #0x400
    beq @020ac130
    b @020ac614
@020ab9c8:
    cmp r5, #0x4000
    bgt @020ab9d8
    beq @020abb04
    b @020ac614
@020ab9d8:
    cmp r5, #0x8000
    beq @020ac1a8
    b @020ac614
@020ab9e4:
    cmp r1, #0
    blt @020ab9f4
    cmp r1, #0x80
    blt @020ab9fc
@020ab9f4:
    mov r0, #0
    b @020aba0c
@020ab9fc:
    mov r2, r1, lsl #1
    ldr r0, [pc, #3584]
    ldrh r0, [r0, r2]
    and r0, r0, #0x100
@020aba0c:
    cmp r0, #0
    beq @020aba38
    mov r1, #0
    mov r0, r8
    mov r2, r1
    blx r9
    mov r1, r0
    ldr r0, [sp, #0x2c]
    add r0, r0, #1
    str r0, [sp, #0x2c]
    b @020ac614
@020aba38:
    cmp r1, #0
    blt @020aba48
    cmp r1, #0x80
    blt @020aba50
@020aba48:
    mov r0, r1
    b @020aba58
@020aba50:
    ldr r0, [pc, #3508]
    ldrb r0, [r0, r1]
@020aba58:
    cmp r0, #0x49
    bgt @020aba84
    bge @020ababc
    cmp r0, #0x2d
    bgt @020abafc
    cmp r0, #0x2b
    blt @020abafc
    beq @020aba98
    cmp r0, #0x2d
    beq @020aba90
    b @020abafc
@020aba84:
    cmp r0, #0x4e
    beq @020abadc
    b @020abafc
@020aba90:
    mov r0, #1
    str r0, [sp, #0x28]
@020aba98:
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    mov r0, #1
    str r0, [sp, #0x18]
    b @020ac614
@020ababc:
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    mov r5, #0x4000
    b @020ac614
@020abadc:
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    mov r5, #0x2000
    b @020ac614
@020abafc:
    mov r5, #2
    b @020ac614
@020abb04:
    mov r5, #1
    add r7, sp, #0x4d
    add r0, sp, #0x76
    mov r6, #4
@020abb14:
    ldrb r3, [r7]
    ldrb r2, [r7, #1]
    add r7, r7, #2
    strb r3, [r0]
    strb r2, [r0, #1]
    add r0, r0, #2
    subs r6, r6, #1
    bne @020abb14
    ldrb r2, [r7]
    add r6, sp, #0x77
    ldr r7, [pc, #3272]
    strb r2, [r0]
    b @020abb68
@020abb48:
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r6, r6, #1
    add r5, r5, #1
    add r4, r4, #1
    blx r9
    mov r1, r0
@020abb68:
    cmp r5, #8
    bge @020abb98
    cmp r1, #0
    blt @020abb80
    cmp r1, #0x80
    blt @020abb88
@020abb80:
    mov r2, r1
    b @020abb8c
@020abb88:
    ldrb r2, [r7, r1]
@020abb8c:
    ldrsb r0, [r6]
    cmp r0, r2
    beq @020abb48
@020abb98:
    cmp r5, #3
    cmpne r5, #8
    bne @020abbf4
    ldr r0, [sp, #0x28]
    cmp r0, #0
    beq @020abbc8
    ldr r1, [pc, #3160]
    mov r0, #0
    ldr r1, [r1]
    bl target_020b3ac8
    bl target_020b37dc
    b @020abbd4
@020abbc8:
    ldr r0, [pc, #3136]
    ldr r0, [r0]
    bl target_020b37dc
@020abbd4:
    ldr r2, [sp, #0x2c]
    add r3, r2, r5
    ldr r2, [sp, #0x18]
    add r3, r2, r3
    ldr r2, [sp, #4]
    add sp, sp, #0xa8
    str r3, [r2]
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
@020abbf4:
    mov r5, #0x1000
    b @020ac614
@020abbfc:
    ldrb r3, [sp, #0x30]
    ldrb r0, [sp, #0x32]
    ldrb r2, [sp, #0x31]
    strb r3, [sp, #0x40]
    strb r0, [sp, #0x42]
    ldrb r3, [sp, #0x33]
    ldrb r0, [sp, #0x34]
    strb r2, [sp, #0x41]
    mov r5, #1
    strb r0, [sp, #0x44]
    mov r6, #0
    add r2, sp, #0x56
    strb r3, [sp, #0x43]
    mov r0, #8
@020abc34:
    strb r6, [r2]
    strb r6, [r2, #1]
    strb r6, [r2, #2]
    strb r6, [r2, #3]
    add r2, r2, #4
    subs r0, r0, #1
    bne @020abc34
    add r7, sp, #0x41
    b @020abc78
@020abc58:
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r7, r7, #1
    add r5, r5, #1
    add r4, r4, #1
    blx r9
    mov r1, r0
@020abc78:
    cmp r5, #4
    bge @020abcac
    cmp r1, #0
    blt @020abc90
    cmp r1, #0x80
    blt @020abc98
@020abc90:
    mov r2, r1
    b @020abca0
@020abc98:
    ldr r0, [pc, #2924]
    ldrb r2, [r0, r1]
@020abca0:
    ldrsb r0, [r7]
    cmp r0, r2
    beq @020abc58
@020abcac:
    sub r0, r5, #3
    cmp r0, #1
    bhi @020abdc0
    cmp r5, #4
    bne @020abd64
    ldr r7, [pc, #2880]
    b @020abcec
@020abcc8:
    add r0, sp, #0x56
    strb r1, [r0, r6]
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r6, r6, #1
    add r4, r4, #1
    blx r9
    mov r1, r0
@020abcec:
    cmp r6, #0x20
    bge @020abd54
    cmp r1, #0
    blt @020abd04
    cmp r1, #0x80
    blt @020abd0c
@020abd04:
    mov r0, #0
    b @020abd18
@020abd0c:
    mov r0, r1, lsl #1
    ldrh r0, [r7, r0]
    and r0, r0, #8
@020abd18:
    cmp r0, #0
    bne @020abcc8
    cmp r1, #0
    blt @020abd30
    cmp r1, #0x80
    blt @020abd38
@020abd30:
    mov r0, #0
    b @020abd44
@020abd38:
    mov r0, r1, lsl #1
    ldrh r0, [r7, r0]
    and r0, r0, #1
@020abd44:
    cmp r0, #0
    bne @020abcc8
    cmp r1, #0x2e
    beq @020abcc8
@020abd54:
    cmp r1, #0x29
    movne r5, #0x1000
    bne @020ac614
    add r6, r6, #1
@020abd64:
    add r0, sp, #0x56
    mov r1, #0
    strb r1, [r0, r6]
    ldr r1, [sp, #0x28]
    cmp r1, #0
    beq @020abd98
    bl target_020a7b3c
    mov r2, r0
    mov r0, #0
    mov r3, r1
    mov r1, r0
    bl target_020b2a5c
    b @020abd9c
@020abd98:
    bl target_020a7b3c
@020abd9c:
    ldr r2, [sp, #0x2c]
    add r2, r2, r5
    add r3, r6, r2
    ldr r2, [sp, #0x18]
    add r3, r2, r3
    ldr r2, [sp, #4]
    add sp, sp, #0xa8
    str r3, [r2]
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
@020abdc0:
    mov r5, #0x1000
    b @020ac614
@020abdc8:
    cmp r1, #0x2e
    bne @020abdf0
    mov r5, #0x10
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac614
@020abdf0:
    cmp r1, #0
    blt @020abe00
    cmp r1, #0x80
    blt @020abe08
@020abe00:
    mov r0, #0
    b @020abe18
@020abe08:
    mov r2, r1, lsl #1
    ldr r0, [pc, #2548]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020abe18:
    cmp r0, #0
    moveq r5, #0x1000
    beq @020ac614
    cmp r1, #0x30
    bne @020abe70
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    cmp r0, #0
    mov r1, r0
    blt @020abe5c
    cmp r0, #0x80
    bge @020abe5c
    ldr r2, [pc, #2480]
    ldrb r0, [r2, r0]
@020abe5c:
    cmp r0, #0x58
    moveq r5, #0x8000
    moveq r10, #1
    movne r5, #4
    b @020ac614
@020abe70:
    mov r5, #8
    b @020ac614
@020abe78:
    cmp r1, #0x30
    movne r5, #8
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020abea0:
    cmp r1, #0
    blt @020abeb0
    cmp r1, #0x80
    blt @020abeb8
@020abeb0:
    mov r0, #0
    b @020abec8
@020abeb8:
    mov r2, r1, lsl #1
    ldr r0, [pc, #2372]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020abec8:
    cmp r0, #0
    bne @020abefc
    cmp r1, #0x2e
    movne r5, #0x40
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    mov r5, #0x20
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020abefc:
    ldrb r2, [sp, #0x84]
    cmp r2, #0x14
    ldrhs r0, [sp, #0x1c]
    addhs r0, r0, #1
    strhs r0, [sp, #0x1c]
    bhs @020abf28
    add r0, r2, #1
    strb r0, [sp, #0x84]
    add r0, sp, #0x80
    add r0, r0, r2
    strb r1, [r0, #5]
@020abf28:
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac614
@020abf44:
    cmp r1, #0
    blt @020abf54
    cmp r1, #0x80
    blt @020abf5c
@020abf54:
    mov r0, #0
    b @020abf6c
@020abf5c:
    mov r2, r1, lsl #1
    ldr r0, [pc, #2208]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020abf6c:
    cmp r0, #0
    moveq r5, #0x1000
    movne r5, #0x20
    b @020ac614
@020abf7c:
    cmp r1, #0
    blt @020abf8c
    cmp r1, #0x80
    blt @020abf94
@020abf8c:
    mov r0, #0
    b @020abfa4
@020abf94:
    mov r2, r1, lsl #1
    ldr r0, [pc, #2152]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020abfa4:
    cmp r0, #0
    moveq r5, #0x40
    beq @020ac614
    ldrb r3, [sp, #0x84]
    cmp r3, #0x14
    bhs @020abfec
    cmp r1, #0x30
    cmpeq r3, #0
    beq @020abfe0
    ldrb r2, [sp, #0x84]
    add r0, sp, #0x80
    add r0, r0, r3
    add r2, r2, #1
    strb r2, [sp, #0x84]
    strb r1, [r0, #5]
@020abfe0:
    ldr r0, [sp, #0x1c]
    sub r0, r0, #1
    str r0, [sp, #0x1c]
@020abfec:
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac614
@020ac008:
    cmp r1, #0
    blt @020ac018
    cmp r1, #0x80
    blt @020ac020
@020ac018:
    mov r0, r1
    b @020ac028
@020ac020:
    ldr r0, [pc, #2020]
    ldrb r0, [r0, r1]
@020ac028:
    cmp r0, #0x45
    movne r5, #0x800
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    mov r5, #0x80
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac054:
    cmp r1, #0x2b
    bne @020ac078
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac0a0
@020ac078:
    cmp r1, #0x2d
    bne @020ac0a0
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    mov r0, #1
    str r0, [sp, #0x24]
@020ac0a0:
    mov r5, #0x100
    b @020ac614
@020ac0a8:
    cmp r1, #0
    blt @020ac0b8
    cmp r1, #0x80
    blt @020ac0c0
@020ac0b8:
    mov r0, #0
    b @020ac0d0
@020ac0c0:
    mov r2, r1, lsl #1
    ldr r0, [pc, #1852]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020ac0d0:
    cmp r0, #0
    moveq r5, #0x1000
    beq @020ac614
    cmp r1, #0x30
    movne r5, #0x400
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    mov r5, #0x200
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac108:
    cmp r1, #0x30
    movne r5, #0x400
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac130:
    cmp r1, #0
    blt @020ac140
    cmp r1, #0x80
    blt @020ac148
@020ac140:
    mov r0, #0
    b @020ac158
@020ac148:
    mov r2, r1, lsl #1
    ldr r0, [pc, #1716]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020ac158:
    cmp r0, #0
    moveq r5, #0x800
    beq @020ac614
    ldr r0, [sp, #0x20]
    sub r2, r1, #0x30
    mov r1, #0xa
    mla r0, r1, r0, r2
    ldr r1, [pc, #1688]
    str r0, [sp, #0x20]
    cmp r0, r1
    ldrgt r0, [sp, #0xd0]
    movgt r1, #1
    strgt r1, [r0]
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac1a8:
    cmp r10, #0x20
    bgt @020ac1f8
    bge @020ac4cc
    cmp r10, #8
    bgt @020ac1ec
    cmp r10, #0
    addge pc, pc, r10, lsl #2
    b @020ac614
    b @020ac614
    b @020ac21c
    b @020ac26c
    b @020ac614
    b @020ac294
    b @020ac614
    b @020ac614
    b @020ac614
    b @020ac3a4
@020ac1ec:
    cmp r10, #0x10
    beq @020ac480
    b @020ac614
@020ac1f8:
    cmp r10, #0x80
    bgt @020ac210
    bge @020ac574
    cmp r10, #0x40
    beq @020ac514
    b @020ac614
@020ac210:
    cmp r10, #0x100
    beq @020ac59c
    b @020ac614
@020ac21c:
    mov r1, #0
    add r0, sp, #0x45
    str r0, [sp, #0x14]
    strb r1, [r0]
    strb r1, [r0, #1]
    strb r1, [r0, #2]
    strb r1, [r0, #3]
    strb r1, [r0, #4]
    strb r1, [r0, #5]
    strb r1, [r0, #6]
    strb r1, [r0, #7]
    mov r0, r8
    mov r2, r1
    str r1, [sp, #8]
    mov r11, r1
    mov r10, #2
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac26c:
    cmp r1, #0x30
    movne r10, #4
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac294:
    cmp r1, #0
    blt @020ac2a4
    cmp r1, #0x80
    blt @020ac2ac
@020ac2a4:
    mov r0, #0
    b @020ac2bc
@020ac2ac:
    mov r2, r1, lsl #1
    ldr r0, [pc, #1360]
    ldrh r0, [r0, r2]
    and r0, r0, #0x400
@020ac2bc:
    cmp r0, #0
    bne @020ac2f0
    cmp r1, #0x2e
    movne r10, #0x10
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    mov r10, #8
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac2f0:
    ldr r2, [sp, #8]
    mov r0, #0xe
    cmp r2, r0
    bhs @020ac388
    mov r0, r2
    add r0, r0, #1
    str r0, [sp, #8]
    ldr r0, [sp, #0x14]
    add r2, r11, r11, lsr #31
    cmp r1, #0
    ldrb r0, [r0, r2, asr #1]
    blt @020ac330
    cmp r1, #0x80
    bge @020ac330
    ldr r2, [pc, #1244]
    ldrb r1, [r2, r1]
@020ac330:
    cmp r1, #0x41
    subge r1, r1, #0x37
    sublt r1, r1, #0x30
    mov r2, r11, lsr #0x1f
    and r3, r1, #0xff
    rsb r1, r2, r11, lsl #31
    adds r1, r2, r1, ror #31
    moveq r1, r3, lsl #4
    add r2, r11, r11, lsr #31
    orrne r0, r0, r3
    andeq r1, r1, #0xff
    orreq r0, r0, r1
    ldr r1, [sp, #0x14]
    add r11, r11, #1
    strb r0, [r1, r2, asr #1]
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac388:
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac614
@020ac3a4:
    cmp r1, #0
    blt @020ac3b4
    cmp r1, #0x80
    blt @020ac3bc
@020ac3b4:
    mov r0, #0
    b @020ac3cc
@020ac3bc:
    mov r2, r1, lsl #1
    ldr r0, [pc, #1088]
    ldrh r0, [r0, r2]
    and r0, r0, #0x400
@020ac3cc:
    cmp r0, #0
    moveq r10, #0x10
    beq @020ac614
    ldr r2, [sp, #8]
    mov r0, #0xe
    cmp r2, r0
    bhs @020ac464
    ldr r0, [sp, #0x14]
    add r2, r11, r11, lsr #31
    cmp r1, #0
    ldrb r0, [r0, r2, asr #1]
    blt @020ac40c
    cmp r1, #0x80
    bge @020ac40c
    ldr r2, [pc, #1024]
    ldrb r1, [r2, r1]
@020ac40c:
    cmp r1, #0x41
    subge r1, r1, #0x37
    sublt r1, r1, #0x30
    mov r2, r11, lsr #0x1f
    and r3, r1, #0xff
    rsb r1, r2, r11, lsl #31
    adds r1, r2, r1, ror #31
    moveq r1, r3, lsl #4
    add r2, r11, r11, lsr #31
    orrne r0, r0, r3
    andeq r1, r1, #0xff
    orreq r0, r0, r1
    ldr r1, [sp, #0x14]
    add r11, r11, #1
    strb r0, [r1, r2, asr #1]
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac464:
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac614
@020ac480:
    cmp r1, #0
    blt @020ac490
    cmp r1, #0x80
    blt @020ac498
@020ac490:
    mov r0, r1
    b @020ac4a0
@020ac498:
    ldr r0, [pc, #876]
    ldrb r0, [r0, r1]
@020ac4a0:
    cmp r0, #0x50
    movne r5, #0x800
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    mov r10, #0x20
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac4cc:
    cmp r1, #0x2d
    moveq r0, #1
    streq r0, [sp, #0xc]
    beq @020ac4f4
    cmp r1, #0x2b
    beq @020ac4f4
    mov r0, r8
    mov r2, #1
    blx r9
    sub r4, r4, #1
@020ac4f4:
    mov r10, #0x40
    add r4, r4, #1
    mov r0, r8
    mov r1, #0
    mov r2, r1
    blx r9
    mov r1, r0
    b @020ac614
@020ac514:
    cmp r1, #0
    blt @020ac524
    cmp r1, #0x80
    blt @020ac52c
@020ac524:
    mov r0, #0
    b @020ac53c
@020ac52c:
    mov r2, r1, lsl #1
    ldr r0, [pc, #720]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020ac53c:
    cmp r0, #0
    moveq r5, #0x1000
    beq @020ac614
    cmp r1, #0x30
    movne r10, #0x100
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    mov r10, #0x80
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac574:
    cmp r1, #0x30
    movne r10, #0x100
    bne @020ac614
    mov r1, #0
    mov r0, r8
    mov r2, r1
    add r4, r4, #1
    blx r9
    mov r1, r0
    b @020ac614
@020ac59c:
    cmp r1, #0
    blt @020ac5ac
    cmp r1, #0x80
    blt @020ac5b4
@020ac5ac:
    mov r0, #0
    b @020ac5c4
@020ac5b4:
    mov r2, r1, lsl #1
    ldr r0, [pc, #584]
    ldrh r0, [r0, r2]
    and r0, r0, #8
@020ac5c4:
    cmp r0, #0
    moveq r5, #0x800
    beq @020ac614
    ldr r0, [sp, #0x10]
    sub r2, r1, #0x30
    mov r1, #0xa
    mla r0, r1, r0, r2
    str r0, [sp, #0x10]
    ldr r1, [pc, #552]
    ldr r0, [sp, #0x20]
    add r4, r4, #1
    cmp r0, r1
    ldrgt r0, [sp, #0xd0]
    movgt r1, #1
    strgt r1, [r0]
    mov r1, #0
    mov r0, r8
    mov r2, r1
    blx r9
    mov r1, r0
@020ac614:
    ldr r0, [sp]
    cmp r4, r0
    bgt @020ac634
    mvn r0, #0
    cmp r1, r0
    beq @020ac634
    tst r5, #0x1800
    beq @020ab928
@020ac634:
    cmp r5, #0x8000
    beq @020ac650
    ldr r0, [pc, #468]
    tst r5, r0
    moveq r0, #1
    movne r0, #0
    b @020ac674
@020ac650:
    sub r0, r4, #1
    cmp r0, #2
    ble @020ac668
    ldr r0, [pc, #440]
    tst r10, r0
    bne @020ac670
@020ac668:
    mov r0, #1
    b @020ac674
@020ac670:
    mov r0, #0
@020ac674:
    cmp r0, #0
    movne r2, #0
    ldrne r0, [sp, #4]
    bne @020ac694
    ldr r0, [sp, #0x2c]
    sub r2, r4, #1
    add r2, r2, r0
    ldr r0, [sp, #4]
@020ac694:
    str r2, [r0]
    mov r0, r8
    mov r2, #1
    blx r9
    cmp r10, #0
    bne @020ac898
    ldr r0, [sp, #0x24]
    ldrb r2, [sp, #0x84]
    cmp r0, #0
    ldrne r0, [sp, #0x20]
    rsbne r0, r0, #0
    strne r0, [sp, #0x20]
    add r0, sp, #0x85
    add r1, r0, r2
    b @020ac6dc
@020ac6d0:
    ldr r0, [sp, #0x1c]
    add r0, r0, #1
    str r0, [sp, #0x1c]
@020ac6dc:
    cmp r2, #0
    sub r2, r2, #1
    beq @020ac6f4
    ldrb r0, [r1, #-1]!
    cmp r0, #0x30
    beq @020ac6d0
@020ac6f4:
    add r0, r2, #1
    strb r0, [sp, #0x84]
    ands r2, r0, #0xff
    bne @020ac718
    add r1, r2, #1
    strb r1, [sp, #0x84]
    add r0, sp, #0x85
    mov r1, #0x30
    strb r1, [r0, r2]
@020ac718:
    ldr r1, [sp, #0x20]
    ldr r0, [sp, #0x1c]
    mov r2, #0x8000
    add r0, r1, r0
    rsb r2, r2, #0
    str r0, [sp, #0x20]
    cmp r0, r2
    blt @020ac740
    cmp r0, r2, lsr #17
    ble @020ac74c
@020ac740:
    ldr r0, [sp, #0xd0]
    mov r1, #1
    str r1, [r0]
@020ac74c:
    ldr r0, [sp, #0xd0]
    ldr r0, [r0]
    cmp r0, #0
    beq @020ac7a8
    ldr r0, [sp, #0x24]
    cmp r0, #0
    movne r0, #0
    addne sp, sp, #0xa8
    movne r1, r0
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [sp, #0x28]
    cmp r0, #0
    ldreq r1, [pc, #0x9c]
    addeq sp, sp, #0xa8
    ldmeqia r1, {r0, r1}
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r1, [pc, #140]
    mov r0, #0
    ldmia r1, {r2, r3}
    mov r1, r0
    bl target_020b2a5c
    add sp, sp, #0xa8
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
@020ac7a8:
    ldr r1, [sp, #0x20]
    add r0, sp, #0x80
    strh r1, [sp, #0x82]
    bl target_020b0f78
    mov r4, r0
    mov r6, r1
    mov r0, #0
    mov r1, r0
    mov r2, r4
    mov r3, r6
    bl target_020b3330
    beq @020ac828
    mov r0, r4
    mov r1, r6
    mov r2, #0
    mov r3, #0x100000
    bl target_020b3208
    bhs @020ac828
    ldr r0, [sp, #0xd0]
    mov r1, #1
    str r1, [r0]
    b @020ac854
    dcd target_020bf9ed
    dcd target_020bf9e8
    dcd target_020bf8e8
    dcd target_020bf868
    dcd target_020c8104
    dcd 0x7fff
    dcd 0xe2c
    dcd 0x18e
    dcd target_020c810c
    dcd 0x7fefffff
@020ac828:
    ldr r3, [pc, #-12]
    mov r0, r4
    mov r1, r6
    mvn r2, #0
    bl target_020b30cc
    bls @020ac854
    ldr r0, [sp, #0xd0]
    mov r2, #1
    ldr r1, [pc, #-48]
    str r2, [r0]
    ldmia r1, {r4, r6}
@020ac854:
    ldr r0, [sp, #0x28]
    cmp r0, #0
    beq @020ac888
    ldr r0, [pc, #-80]
    tst r5, r0
    beq @020ac888
    mov r0, #0
    mov r1, r0
    mov r2, r4
    mov r3, r6
    bl target_020b2a5c
    mov r4, r0
    mov r6, r1
@020ac888:
    add sp, sp, #0xa8
    mov r0, r4
    mov r1, r6
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
@020ac898:
    ldr r0, [sp, #0xc]
    add r4, sp, #0x38
    cmp r0, #0
    ldrne r0, [sp, #0x10]
    ldrb r3, [sp, #0x45]
    rsbne r0, r0, #0
    strne r0, [sp, #0x10]
    ldr r1, [sp, #0x10]
    ldr r0, [sp, #8]
    mov r2, #0
    add r0, r1, r0, lsl #2
    str r0, [sp, #0x10]
    mov r1, #0x80
    b @020ac8e0
@020ac8d0:
    ldr r0, [sp, #0x10]
    add r2, r2, #1
    sub r0, r0, #1
    str r0, [sp, #0x10]
@020ac8e0:
    cmp r2, #4
    bhs @020ac8f0
    tst r3, r1, asr r2
    beq @020ac8d0
@020ac8f0:
    adds r5, r2, #1
    beq @020ac93c
    add r0, sp, #0x4c
    add r3, sp, #0x45
    str r0, [sp, #0x14]
    mov r1, #0
    cmp r0, r3
    blo @020ac93c
    rsb r6, r5, #8
@020ac914:
    ldr r0, [sp, #0x14]
    ldrb r0, [r0]
    orr r2, r1, r0, lsl r5
    mov r1, r0, asr r6
    ldr r0, [sp, #0x14]
    and r1, r1, #0xff
    strb r2, [r0], #-1
    str r0, [sp, #0x14]
    cmp r0, r3
    bhs @020ac914
@020ac93c:
    mov r2, #0
    mov r6, r2
    strb r2, [r4]
    strb r2, [r4, #1]
    strb r2, [r4, #2]
    strb r2, [r4, #3]
    strb r2, [r4, #4]
    strb r2, [r4, #5]
    strb r2, [r4, #6]
    strb r2, [r4, #7]
    mov r3, #0xc
    mov r7, #1
    mov r0, #0xff
    add r1, sp, #0x45
@020ac974:
    add r5, r2, #8
    cmp r5, #0x34
    ldrb r5, [r1, r6]
    rsbhi r8, r2, #0x34
    and r11, r3, #7
    andhi r5, r5, r0, lsl r8
    andhi r5, r5, #0xff
    mov r8, r5, asr r11
    and r9, r8, #0xff
    ldrb r10, [r4, r7]
    rsb r8, r11, #8
    mov r5, r5, lsl r8
    orr r9, r10, r9
    strb r9, [r4, r7]
    add r7, r7, #1
    add r2, r2, #8
    ldrb r8, [r4, r7]
    and r5, r5, #0xff
    cmp r2, #0x34
    orr r5, r8, r5
    strb r5, [r4, r7]
    add r3, r3, #8
    add r6, r6, #1
    blo @020ac974
    ldr r0, [sp, #0x10]
    mov r1, #0x800
    add r0, r0, #0xfe
    add r2, r0, #0x300
    rsb r1, r1, #0
    tst r2, r1
    beq @020aca0c
    ldr r2, [sp, #0xd0]
    mov r3, #1
    mov r0, #0
    add sp, sp, #0xa8
    mov r1, r0
    str r3, [r2]
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
@020aca0c:
    ldrb r0, [r4, #1]
    mov r2, r2, lsl #0x15
    ldrb r1, [r4]
    orr r0, r0, r2, lsr #17
    strb r0, [r4, #1]
    ldr r0, [sp, #0x28]
    orr r1, r1, r2, lsr #25
    cmp r0, #0
    andne r0, r1, #0xff
    strb r1, [r4]
    orrne r0, r0, #0x80
    strneb r0, [r4]
    mov r3, #0
@020aca40:
    rsb r1, r3, #7
    ldrb r2, [r4, r3]
    ldrb r0, [r4, r1]
    strb r0, [r4, r3]
    add r3, r3, #1
    strb r2, [r4, r1]
    cmp r3, #4
    blt @020aca40
    ldmia r4, {r0, r1}
    add sp, sp, #0xa8
    ldmfd sp!, {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
}
