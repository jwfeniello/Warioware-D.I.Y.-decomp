// CodeWarrior runtime library routine _fdiv, transcribed from the retail code.
extern "C" {
}

extern "C" asm void main_020b3424_usa_runtime_fdiv(void) {
    stmdb sp!, {lr}
    mov r12, #0xff
    ands r3, r12, r0, lsr #23
    cmpne r3, #0xff
    beq @020b35f8
    ands r12, r12, r1, lsr #23
    cmpne r12, #0xff
    beq @020b3634
    orr r1, r1, #0x800000
    orr r0, r0, #0x800000
    bic r2, r0, #0xff000000
    bic lr, r1, #0xff000000
    cmp r2, lr
    movlo r2, r2, lsl #1
    sublo r3, r3, #1
    teq r0, r1
    sub r0, pc, #0x94
    ldrb r1, [r0, lr, lsr #15]
    rsb lr, lr, #0
    mov r0, lr, asr #1
    mul r0, r1, r0
    add r0, r0, #0x80000000
    mov r0, r0, lsr #6
    mul r0, r1, r0
    mov r0, r0, lsr #0xe
    mul r1, lr, r0
    sub r12, r3, r12
    mov r1, r1, lsr #0xc
    mul r1, r0, r1
    mov r0, r0, lsl #0xe
    add r0, r0, r1, lsr #15
    umull r1, r0, r2, r0
    mov r3, r0
    orrmi r0, r0, #0x80000000
    adds r12, r12, #0x7e
    bmi @020b36fc
    cmp r12, #0xfe
    bge @020b37b0
    add r0, r0, r12, lsl #23
    mov r12, r1, lsr #0x1c
    cmp r12, #7
    beq @020b35d8
    add r0, r0, r1, lsr #31
    ldmia sp!, {lr}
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
@020b35d8:
    dcd 0xe1a01083
    dcd 0xe2811001
    dcd 0xe26ee000
    dcd 0xe001019e
    dcd 0xe1510c02
    dcd 0x42800001
    dcd 0xe8bd4000
    dcd 0xe12fff1e
@020b35f8:
    dcd 0xe020e001
    dcd 0xe20ee102
    dcd 0xe3530000
    dcd 0xa000011
    dcd 0xe1b00480
    dcd 0x1a000061
    dcd 0xe1a0cba1
    dcd 0xe1a01481
    dcd 0xe21cc0ff
    dcd 0xa000059
    dcd 0xe35c00ff
    dcd 0xba000057
    dcd 0xe3510000
    dcd 0xa00005c
    dcd 0xea000052
@020b3634:
    dcd 0xe020e001
    dcd 0xe20ee102
    dcd 0xe35c0000
    dcd 0xa00001b
    dcd 0xe1b01481
    dcd 0x1a00004c
    dcd 0xea00005f
    dcd 0xe1b02480
    dcd 0xa00000a
    dcd 0xe16f3f12
    dcd 0xe1b02312
    dcd 0xe2633000
    dcd 0xe1a02422
    dcd 0xe01ccba1
    dcd 0xa00001a
    dcd 0xe35c00ff
    dcd 0xafffff2
    dcd 0xe3811502
    dcd 0xe3c1e4ff
    dcd 0xeaffff73
    dcd 0xe1a0cba1
    dcd 0xe1a01481
    dcd 0xe21cc0ff
    dcd 0xa000004
    dcd 0xe35c00ff
    dcd 0xba00004c
    dcd 0xe3510000
    dcd 0xa00004a
    dcd 0xea000035
    dcd 0xe3510000
    dcd 0xa00003c
    dcd 0xea000046
    dcd 0xe1b0c481
    dcd 0xa000032
    dcd 0xe1a0e00c
    dcd 0xe16fcf1e
    dcd 0xe1b0ec1e
    dcd 0xe26cc000
    dcd 0xe1a0e42e
    dcd 0xe3800502
    dcd 0xe3c024ff
    dcd 0xeaffff5d
    dcd 0xe1b0c481
    dcd 0xa000028
    dcd 0xe1a0e00c
    dcd 0xe16fcf1e
    dcd 0xe1b0ec1e
    dcd 0xe26cc000
    dcd 0xe1a0e42e
    dcd 0xeaffff55
@020b36fc:
    dcd 0xe2000102
    dcd 0xe37c0018
    dcd 0xa000019
    dcd 0x4a00002e
    dcd 0xe28c1017
    dcd 0xe1a02112
    dcd 0xe26cc000
    dcd 0xe1a03c33
    dcd 0xe1800003
    dcd 0xe26ee000
    dcd 0xe001039e
    dcd 0xe1510002
    dcd 0x8bd4000
    dcd 0x12fff1e
    dcd 0xe081100e
    dcd 0xe1510002
    dcd 0xa000008
    dcd 0x42800001
    dcd 0x5041100e
    dcd 0xe08e1081
    dcd 0xe1510082
    dcd 0xe2003001
    dcd 0x42800001
    dcd 0x800003
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe2800001
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe172000e
    dcd 0x12800001
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe1a00001
    dcd 0xea000003
    dcd 0xe3a004ff
    dcd 0xe18e00a0
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe3e00102
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe3e00102
    dcd 0xe8bd4000
    dcd 0xe12fff1e
@020b37b0:
    dcd 0xe3100102
    dcd 0xe3a004ff
    dcd 0x11a000c0
    dcd 0x1a000a0
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe8bd4000
    dcd 0xe12fff1e
    dcd 0xe1a0000e
    dcd 0xe8bd4000
    dcd 0xe12fff1e
}
