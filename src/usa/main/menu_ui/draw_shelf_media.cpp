// Hand-written assembly routine, transcribed from the retail code.
extern "C" {
extern unsigned char target_020b800c[];
void target_0200a514(void);
void target_0200a5b4(void);
void target_0203d358(void);
}

// ShelfMedia's DRAW (vtable 020c1d28, slot 8): draws an item of the shelf.
// r5 is the ShelfMedia. Nothing when it is hidden or off the screen. Takes
// the OAM entries of the item's cell (target_0200a5b4, which builds them
// from the sprite image), and:
// - with one of the marks in byte 0x172 (bit 3, bit 0, or a number in bits
//   1-2) puts one more entry before them, a copy of the first with other
//   tiles and position; the one of bit 3 bobs up and down with the timer
//   (table target_020b800c);
// - gives the two entries of the package the palettes of `color` (0x170)
//   and `accentColor` (0x171), another shade when both are the same; bit 6
//   darkens both (probably);
// - for a special design or a locked item (bits 4 and 5) only adds byte
//   0x173 to the palette.
// Then enters them in the OAM manager (target_0200a514).
extern "C" asm void main_0203cf00_usa_asm(void) {
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x18
    mov r5, r0
    ldrb r0, [r5, #0x20]
    mov r0, r0, lsl #0x1c
    movs r0, r0, lsr #0x1f
    beq @0203d348
    ldrb r0, [r5, #0x40]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    beq @0203d348
    ldrsh r2, [r5, #0x10]
    mvn r0, #0xf
    cmp r2, r0
    ble @0203d348
    cmp r2, #0x110
    bge @0203d348
    ldrsh r1, [r5, #0x12]
    cmp r1, r0
    ble @0203d348
    cmp r1, #0xd0
    bge @0203d348
    mov r0, r2, lsl #0xc
    str r0, [r5, #0xcc]
    ldrsh r1, [r5, #0x12]
    add r0, r5, #0x100
    add r2, sp, #0
    mov r1, r1, lsl #0xc
    str r1, [r5, #0xd0]
    ldrsh r1, [r0, #0x6c]
    add r0, r5, #0xc8
    mov r3, #2
    bl target_0200a5b4
    ldrb r1, [r5, #0x172]
    mov r4, r0
    mov r3, #0
    mov r0, r1, lsl #0x1c
    movs r0, r0, lsr #0x1f
    bne @0203cfb4
    mov r0, r1, lsl #0x1f
    movs r0, r0, lsr #0x1f
    bne @0203cfb4
    mov r0, r1, lsl #0x1d
    movs r0, r0, lsr #0x1e
    beq @0203d1a0
@0203cfb4:
    sub r0, r4, #1
    cmp r0, #1
    bhi @0203d1a0
    add r0, sp, #0x10
    add r1, sp, #8
    add r4, r4, #1
    bl target_0203d358
    add r0, sp, #8
    add r1, sp, #0
    bl target_0203d358
    ldrb r0, [r5, #0x172]
    mov r1, r0, lsl #0x1c
    movs r1, r1, lsr #0x1f
    beq @0203d084
    add r0, r5, #0x100
    ldrh r2, [r0, #0x64]
    ldr r1, [sp]
    mov r0, #0x400
    mov r2, r2, lsl #0x16
    mov r2, r2, lsr #0x16
    ldr r3, [sp, #4]
    rsb r0, r0, #0
    add r2, r2, #0xc
    bic r1, r1, #0xc0000000
    orr r1, r1, #0x40000000
    and r3, r3, r0
    and r0, r2, r0, lsr #22
    orr r2, r3, r0
    ldr r0, =0xfe00ffff
    str r2, [sp, #4]
    str r1, [sp]
    ldrsh r2, [r5, #0x10]
    and r3, r1, r0
    ldr r1, =target_020b800c
    sub r0, r2, #8
    mov r0, r0, lsl #0x17
    orr r6, r3, r0, lsr #7
    str r6, [sp]
    ldr r2, [r5, #0xc]
    ldrsh r3, [r5, #0x12]
    mov r0, r2, asr #0xb
    add r0, r2, r0, lsr #20
    mov r0, r0, asr #0xc
    and r0, r0, #0x1f
    ldrsb r0, [r1, r0]
    sub r1, r3, #0x14
    bic r2, r6, #0xff
    add r0, r1, r0
    and r0, r0, #0xff
    orr r0, r2, r0
    str r0, [sp]
    b @0203d184
@0203d084:
    mov r1, r0, lsl #0x1f
    movs r1, r1, lsr #0x1f
    add r1, r5, #0x100
    beq @0203d110
    ldrh r2, [r1, #0x64]
    mov r3, r0, lsl #0x1d
    ldr r1, [sp]
    mov r2, r2, lsl #0x16
    mov r0, #0x400
    mov r6, r3, lsr #0x1e
    mov r3, r2, lsr #0x16
    bic r1, r1, #0xc0000000
    orr r2, r1, #0x80000000
    ldr r12, [sp, #4]
    ldr r1, =0xfe00ffff
    rsb r0, r0, #0
    add r3, r3, r6, lsl #2
    and r6, r12, r0
    and r0, r3, r0, lsr #22
    orr r0, r6, r0
    str r2, [sp]
    str r0, [sp, #4]
    ldrsh r0, [r5, #0x10]
    and r1, r2, r1
    sub r0, r0, #0x10
    mov r0, r0, lsl #0x17
    orr r1, r1, r0, lsr #7
    str r1, [sp]
    ldrsh r0, [r5, #0x12]
    bic r1, r1, #0xff
    sub r0, r0, #0x10
    and r0, r0, #0xff
    orr r0, r1, r0
    str r0, [sp]
    b @0203d184
@0203d110:
    ldrh r3, [r1, #0x64]
    mov r1, #0x400
    ldr r2, [sp]
    mov r3, r3, lsl #0x16
    mov r3, r3, lsr #0x16
    mov r6, r0, lsl #0x1d
    add r3, r3, #0xc
    bic r0, r2, #0xc0000000
    orr r2, r0, #0x40000000
    ldr r12, [sp, #4]
    rsb r1, r1, #0
    add r3, r3, r6, lsr #30
    and r6, r12, r1
    and r1, r3, r1, lsr #22
    orr r1, r6, r1
    str r2, [sp]
    str r1, [sp, #4]
    ldr r0, =0xfe00ffff
    ldrsh r1, [r5, #0x10]
    and r2, r2, r0
    mov r0, r1, lsl #0x17
    orr r1, r2, r0, lsr #7
    str r1, [sp]
    ldrsh r0, [r5, #0x12]
    bic r1, r1, #0xff
    sub r0, r0, #2
    and r0, r0, #0xff
    orr r0, r1, r0
    str r0, [sp]
@0203d184:
    ldr r1, [sp, #4]
    ldr r0, [sp]
    bic r1, r1, #0xf000
    bic r0, r0, #0xc000
    str r1, [sp, #4]
    str r0, [sp]
    mov r3, #1
@0203d1a0:
    ldrb r1, [r5, #0x172]
    mov r0, r1, lsl #0x1b
    movs r2, r0, lsr #0x1f
    bne @0203d300
    mov r0, r1, lsl #0x1a
    movs r0, r0, lsr #0x1f
    bne @0203d300
    mov r0, r1, lsl #0x19
    movs r0, r0, lsr #0x1f
    beq @0203d218
    add r2, sp, #0
    add r0, r2, r3, lsl #3
    ldr r6, [r0, #4]
    add r1, r3, #1
    add r2, r2, r1, lsl #3
    mov r1, r6, lsl #0x10
    mov r1, r1, lsr #0x1c
    sub r1, r1, #3
    bic r6, r6, #0xf000
    mov r1, r1, lsl #0x1c
    orr r1, r6, r1, lsr #16
    str r1, [r0, #4]
    ldr r1, [r2, #4]
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x1c
    sub r0, r0, #3
    bic r1, r1, #0xf000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #16
    str r0, [r2, #4]
@0203d218:
    ldrb r2, [r5, #0x170]
    ldrb r0, [r5, #0x171]
    cmp r2, r0
    beq @0203d280
    add lr, sp, #0
    add r0, r3, #1
    add r6, lr, r0, lsl #3
    ldr r12, [r6, #4]
    sub r0, r2, #3
    mov r1, r12, lsl #0x10
    add r0, r0, r1, lsr #28
    bic r1, r12, #0xf000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #16
    str r0, [r6, #4]
    add r3, lr, r3, lsl #3
    ldrb r0, [r5, #0x171]
    ldr r2, [r3, #4]
    mov r1, r2, lsl #0x10
    sub r0, r0, #6
    add r0, r0, r1, lsr #28
    bic r2, r2, #0xf000
    mov r0, r0, lsl #0x1c
    orr r0, r2, r0, lsr #16
    str r0, [r3, #4]
    b @0203d330
@0203d280:
    add r0, sp, #0
    add r1, r3, #1
    add r1, r0, r1, lsl #3
    ldr lr, [r1, #4]
    sub r2, r2, #3
    mov r12, lr, lsl #0x10
    add r2, r2, r12, lsr #28
    bic r12, lr, #0xf000
    mov r2, r2, lsl #0x1c
    orr r2, r12, r2, lsr #16
    str r2, [r1, #4]
    ldrb r1, [r5, #0x170]
    cmp r1, #6
    addls pc, pc, r1, lsl #2
    b @0203d330
    b @0203d2d8
    b @0203d2d8
    b @0203d330
    b @0203d2d8
    b @0203d330
    b @0203d330
    b @0203d2d8
@0203d2d8:
    add r2, r0, r3, lsl #3
    ldr r1, [r2, #4]
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x1c
    add r0, r0, #1
    bic r1, r1, #0xf000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #16
    str r0, [r2, #4]
    b @0203d330
@0203d300:
    cmp r2, #0
    beq @0203d330
    add r3, sp, #4
    add r0, r5, #0x100
    ldr r2, [r3]
    ldrsb r0, [r0, #0x73]
    mov r1, r2, lsl #0x10
    bic r2, r2, #0xf000
    add r0, r0, r1, lsr #28
    mov r0, r0, lsl #0x1c
    orr r0, r2, r0, lsr #16
    str r0, [r3]
@0203d330:
    add r0, r5, #0x100
    ldrsh r1, [r0, #0x6c]
    add r2, sp, #0
    mov r3, r4
    add r0, r5, #0xc8
    bl target_0200a514
@0203d348:
    add sp, sp, #0x18
    ldmfd sp!, {r4, r5, r6, pc}
}
