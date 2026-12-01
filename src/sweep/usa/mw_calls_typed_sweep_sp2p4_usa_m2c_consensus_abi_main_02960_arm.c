/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_020c77c0;
extern s32 target_020c78b8;
extern s32 target_020c78c0;
extern s32 target_020c78c8;
extern s32 target_020c78d0;
extern s32 target_020c78d8;
extern s32 target_020c78dc;
extern s32 target_020c78ec;
extern s32 target_020c78f8;
s32 target_02055f18(u8 *, M2C_UNK *, M2C_UNK *, M2C_UNK *);
s32 target_020560a0(u8 *, M2C_UNK *, M2C_UNK *, s32);
void target_02077458(void *, s32, s32);
void target_02077540(void *, s32, s32);

s32 main_02077c44_usa_m2c_consensus_abi_sweep_sp2p4_natural(void *arg0) {
    s32 *temp_r3;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78c0, temp_r3);
    }
    temp_r3_2 = M2C_FIELD(temp_r4, s32 **, 0x10);
    if (temp_r3_2 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78c8, temp_r3_2);
    }
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d0, M2C_FIELD(temp_r4, s32 *, 0x14));
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d8, M2C_FIELD(temp_r4, s32 *, 0x18));
    temp_r3_3 = M2C_FIELD(temp_r4, s32 **, 0x1C);
    if (temp_r3_3 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78dc, temp_r3_3);
    }
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78ec, M2C_FIELD(temp_r4, s32 *, 0x20));
    target_02077540(arg0, M2C_FIELD(temp_r4, s32 *, 0x24), M2C_FIELD(temp_r4, s32 *, 0x28));
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78f8, M2C_FIELD(temp_r4, s32 *, 0x2C));
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

s32 main_02077fcc_usa_m2c_consensus_abi_sweep_sp2p4_natural(void *arg0) {
    s32 *temp_r3;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78b8, M2C_FIELD(temp_r4, s32 **, 0));
    temp_r3 = M2C_FIELD(temp_r4, s32 **, 0xC);
    if (temp_r3 != NULL) {
        target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78c0, temp_r3);
    }
    target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c78d8, 1);
    target_02077458(arg0, M2C_FIELD(temp_r4, s32 *, 4), M2C_FIELD(temp_r4, s32 *, 8));
    return 0;
}

