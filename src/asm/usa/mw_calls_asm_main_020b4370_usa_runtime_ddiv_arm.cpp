// CodeWarrior runtime library routine _ddiv, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b4370_usa_runtime_ddiv(void) {
    stmfd sp!, {r4, r5, r6, lr}
    ldr lr, [pc, #1332]
    eor r4, r1, r3
    ands r12, lr, r1, lsr #19
    cmpne r12, lr
    beq @020b471c
    bic r1, r1, lr, lsl #20
    orr r1, r1, #0x100000
    add r12, r12, r4, lsr #31
    ands r4, lr, r3, lsr #19
    cmpne r4, lr
    beq @020b47b4
    bic r3, r3, lr, lsl #20
    orr r3, r3, #0x100000
    sub r12, r12, r4
    cmp r1, r3
    cmpeq r0, r2
    bhs @020b43c4
    adds r0, r0, r0
    adc r1, r1, r1
    sub r12, r12, #2
@020b43c4:
    sub r4, pc, #0x24
    ldrb lr, [r4, r3, lsr #12]
    rsbs r2, r2, #0
    rsc r3, r3, #0
    mov r4, #0x20000000
    mla r5, lr, r3, r4
    mov r6, r3, lsl #0xa
    mov r5, r5, lsr #7
    mul lr, r5, lr
    orr r6, r6, r2, lsr #22
    mov lr, lr, lsr #0xd
    mul r5, lr, r6
    mov r6, r1, lsl #0xa
    orr r6, r6, r0, lsr #22
    mov r5, r5, lsr #0x10
    mul r5, lr, r5
    mov lr, lr, lsl #0xe
    add lr, lr, r5, lsr #16
    umull r5, r6, lr, r6
    umull r4, r5, r6, r2
    mla r5, r3, r6, r5
    mov r4, r4, lsr #0x1a
    orr r4, r4, r5, lsl #6
    add r4, r4, r0, lsl #2
    umull lr, r5, r4, lr
    mov r4, #0
    adds r5, r5, r6, lsl #24
    adc r4, r4, r6, lsr #8
    cmp r12, #0x800
    bge @020b45a8
    add r12, r12, #0x7f0
    adds r12, r12, #0xc
    bmi @020b45c0
    orr r1, r4, r12, lsl #31
    bic r12, r12, #1
    add r1, r1, r12, lsl #19
    tst lr, #0x80000000
    bne @020b4498
    rsbs r2, r2, #0
    mov r4, r4, lsl #1
    add r4, r4, r5, lsr #31
    mul lr, r2, r4
    mov r6, #0
    mov r4, r5, lsl #1
    orr r4, r4, #1
    umlal r6, lr, r4, r2
    rsc r3, r3, #0
    mla lr, r4, r3, lr
    cmp lr, r0, lsl #21
    bmi @020b4498
    mov r0, r5
    ldmfd sp!, {r4, r5, r6, lr}
    bx lr
@020b4498:
    adds r0, r5, #1
    adc r1, r1, #0
    ldmfd sp!, {r4, r5, r6, lr}
    bx lr
    dcd 0xfdfeffff
    dcd 0xf9fafbfc
    dcd 0xf5f6f7f8
    dcd 0xf1f2f3f4
    dcd 0xeeeff0f0
    dcd 0xeaebeced
    dcd 0xe7e8e9ea
    dcd 0xe4e5e6e6
    dcd 0xe1e2e2e3
    dcd 0xdedfdfe0
    dcd 0xdbdcdcdd
    dcd 0xd8d9d9da
    dcd 0xd5d6d7d7
    dcd 0xd2d3d4d4
    dcd 0xd0d0d1d2
    dcd 0xcdcececf
    dcd 0xcbcbcccc
    dcd 0xc8c9c9ca
    dcd 0xc6c6c7c8
    dcd 0xc3c4c5c5
    dcd 0xc1c2c2c3
    dcd 0xbfbfc0c0
    dcd 0xbdbdbebe
    dcd 0xbabbbcbc
    dcd 0xb8b9b9ba
    dcd 0xb6b7b7b8
    dcd 0xb4b5b5b6
    dcd 0xb2b3b3b4
    dcd 0xb0b1b1b2
    dcd 0xafafafb0
    dcd 0xadadaeae
    dcd 0xababacac
    dcd 0xa9aaaaaa
    dcd 0xa7a8a8a9
    dcd 0xa6a6a7a7
    dcd 0xa4a4a5a5
    dcd 0xa2a3a3a4
    dcd 0xa1a1a2a2
    dcd 0x9fa0a0a0
    dcd 0x9e9e9e9f
    dcd 0x9c9d9d9d
    dcd 0x9b9b9b9c
    dcd 0x999a9a9a
    dcd 0x98989999
    dcd 0x96979798
    dcd 0x95959696
    dcd 0x94949495
    dcd 0x92939393
    dcd 0x91919292
    dcd 0x90909191
    dcd 0x8f8f8f90
    dcd 0x8d8e8e8e
    dcd 0x8c8c8d8d
    dcd 0x8b8b8c8c
    dcd 0x8a8a8a8b
    dcd 0x8989898a
    dcd 0x88888888
    dcd 0x86878787
    dcd 0x85868686
    dcd 0x84858585
    dcd 0x83838484
    dcd 0x82828383
    dcd 0x81818282
    dcd 0x80808181
@020b45a8:
    dcd 0xe1b01f8c
    dcd 0xe381147f
    dcd 0xe381160f
    dcd 0xe3a00000
    dcd 0xe8bd4070
    dcd 0xe12fff1e
@020b45c0:
    dcd 0xe1e060cc
    dcd 0xe3560034
    dcd 0xca00004f
    dcd 0xa000045
    dcd 0xe3560014
    dcd 0xaa00000b
    dcd 0xe2666013
    dcd 0xe1a0e610
    dcd 0xe2666014
    dcd 0xe1a00635
    dcd 0xe2666020
    dcd 0xe1800614
    dcd 0xe2666020
    dcd 0xe1a04634
    dcd 0xe1841f8c
    dcd 0xe1a0c00e
    dcd 0xe3a0e000
    dcd 0xea00000b
    dcd 0xe2666033
    dcd 0xe1a0e611
    dcd 0xe1a01f8c
    dcd 0xe2666020
    dcd 0xe18ec630
    dcd 0xe2666020
    dcd 0xe1a0e610
    dcd 0xe1a05aa5
    dcd 0xe1855584
    dcd 0xe266601f
    dcd 0xe1a00635
    dcd 0xe3a04000
    dcd 0xe2722000
    dcd 0xe0040492
    dcd 0xe3a05000
    dcd 0xe0a45092
    dcd 0xe2e33000
    dcd 0xe0244390
    dcd 0xe154000c
    dcd 0x155000e
    dcd 0x8bd4070
    dcd 0x12fff1e
    dcd 0xe0955002
    dcd 0xe0a44003
    dcd 0xe154000c
    dcd 0x4a00001a
    dcd 0x1a000002
    dcd 0xe155000e
    dcd 0xa000013
    dcd 0x3a000016
    dcd 0xe0555002
    dcd 0xe0c44003
    dcd 0xe0955005
    dcd 0xe0a44004
    dcd 0xe0955002
    dcd 0xe0a44003
    dcd 0xe09ee00e
    dcd 0xe0acc00c
    dcd 0xe154000c
    dcd 0x4a000008
    dcd 0x18bd4070
    dcd 0x112fff1e
    dcd 0xe155000e
    dcd 0x3a000004
    dcd 0x18bd4070
    dcd 0x112fff1e
    dcd 0xe3100001
    dcd 0x8bd4070
    dcd 0x12fff1e
    dcd 0xe2900001
    dcd 0xe2a11000
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe2900001
    dcd 0xe2a11000
    dcd 0xeaffffe7
    dcd 0xe2722000
    dcd 0xe2e33000
    dcd 0xe1510003
    dcd 0x1500002
    dcd 0xe1a01f8c
    dcd 0xe3a00000
    dcd 0x13a00001
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe1a01f8c
    dcd 0xe3a00000
    dcd 0xe8bd4070
    dcd 0xe12fff1e
@020b471c:
    dcd 0xe1905081
    dcd 0xa000046
    dcd 0xe15c000e
    dcd 0xa000015
    dcd 0xe1b01601
    dcd 0xa00000a
    dcd 0xe16f5f11
    dcd 0xe1b01511
    dcd 0xe04cc005
    dcd 0xe28c501f
    dcd 0xe1a015a1
    dcd 0xe1811530
    dcd 0xe2655020
    dcd 0xe1a00510
    dcd 0xe1a0c08c
    dcd 0xe18ccfa4
    dcd 0xeaffff0c
    dcd 0xe3e0c013
    dcd 0xe16f5f10
    dcd 0xe1b00510
    dcd 0xe04cc005
    dcd 0xe1a015a0
    dcd 0xe1a00a80
    dcd 0xe1a0c08c
    dcd 0xe18ccfa4
    dcd 0xeaffff03
    dcd 0xe1905601
    dcd 0x1a000036
    dcd 0xe3c35102
    dcd 0xe155098e
    dcd 0x2a000003
    dcd 0xe2035102
    dcd 0xe0251001
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe1925603
    dcd 0x1a000035
    dcd 0xea00003a
@020b47b4:
    dcd 0xe1925083
    dcd 0xa00001b
    dcd 0xe154000e
    dcd 0xa000013
    dcd 0xe1b03603
    dcd 0xa000009
    dcd 0xe16f5f13
    dcd 0xe1b03513
    dcd 0xe0444005
    dcd 0xe284501f
    dcd 0xe1a035a3
    dcd 0xe1833532
    dcd 0xe2655020
    dcd 0xe1a02512
    dcd 0xe1a04084
    dcd 0xeafffeec
    dcd 0xe3e04013
    dcd 0xe16f5f12
    dcd 0xe1b02512
    dcd 0xe0444005
    dcd 0xe1a035a2
    dcd 0xe1a02a82
    dcd 0xe1a04084
    dcd 0xeafffee4
    dcd 0xe1925603
    dcd 0x1a00001a
    dcd 0xe1a01f8c
    dcd 0xe3a00000
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe1a01f8c
    dcd 0xe181198e
    dcd 0xe3a00000
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe1925083
    dcd 0xa000015
    dcd 0xe3c35102
    dcd 0xe155098e
    dcd 0x3520000
    dcd 0x8a00000b
    dcd 0xe0211003
    dcd 0xe2011102
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe3110702
    dcd 0xa00000b
    dcd 0xe3c35102
    dcd 0xe155098e
    dcd 0x3520000
    dcd 0x8a000001
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe3130702
    dcd 0xa000003
    dcd 0xe1a01003
    dcd 0xe1a00002
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xe381147f
    dcd 0xe381173e
    dcd 0xe8bd4070
    dcd 0xe12fff1e
    dcd 0xffe
}
