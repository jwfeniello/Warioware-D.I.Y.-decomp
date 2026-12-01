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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK * target_020263b8(void);
extern M2C_UNK target_02204fa0;
extern s32 target_02203afc;
extern s32 target_02204fac;
extern void *target_021a2b90;
s32 target_02026780(void);
void target_02026790(void **, void *, s32, s32);
void target_021e6ec4(void *);
void target_021eaec8(void *);
void target_021eb1cc(void *);

void ov005_021ea128_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    target_021e6ec4(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xc50);
}

void ov005_021eaae8_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xbd0);
}

void ov005_021ead5c_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    s32 sp0;
    s32 *temp_r4;
    s32 *var_r0;
    s32 temp_r0;

    temp_r4 = target_020263b8();
    temp_r0 = target_02026780();
    sp0 = temp_r0;
    if (temp_r0 < (s32) M2C_FIELD(&target_02204fa0, s32 *, 0xC)) {
        var_r0 = &sp0;
    } else {
        var_r0 = &target_02204fac;
    }
    M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) = (s32) *var_r0;
    if ((M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) != 0) && (sp0 >= 1)) {
        target_02026790((void **) temp_r4, target_021a2b90 + 0x1BC8, sp0 - 1, 1);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xbb0);
        return;
    }
    target_021eaec8(arg0);
}

void ov005_021eaf6c_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    s32 sp0;
    s32 *temp_r4;
    s32 *var_r0;
    s32 temp_r0;
    s32 temp_r3;

    temp_r4 = target_020263b8();
    temp_r0 = target_02026780();
    sp0 = temp_r0;
    if (temp_r0 < 8) {
        var_r0 = &sp0;
    } else {
        var_r0 = &target_02203afc;
    }
    M2C_FIELD(target_021a2b90, s32 *, 0x1044) = (s32) *var_r0;
    temp_r3 = M2C_FIELD(target_021a2b90, s32 *, 0x1044);
    if ((temp_r3 != 0) && (sp0 >= temp_r3)) {
        target_02026790((void **) temp_r4, target_021a2b90 + 0x1048, sp0 - temp_r3, temp_r3);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x498);
        return;
    }
    target_021eb1cc(arg0);
}

