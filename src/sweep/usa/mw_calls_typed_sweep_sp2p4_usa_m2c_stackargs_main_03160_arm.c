/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemMove target_020a8c64
/* NAMES END */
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
extern M2C_UNK target_021d4680;
s32 target_02082980(void *);
u32 target_0207e784(s16 *, u32, s16 *, u32);
void MemMove(u32, u32, s32);

void main_0207df64_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r1 == NULL) {
        return;
    }
    M2C_FIELD(temp_r1, s8 *, 8) = 0xA;
    M2C_FIELD(temp_r1, s32 *, 0x44) = 0;
}

void main_0207dff0_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r1 == NULL) {
        return;
    }
    M2C_FIELD(temp_r1, void **, 0) = (void *) M2C_FIELD(&target_021d4680, void **, 4);
    M2C_FIELD(temp_r1, s8 *, 8) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x44) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x60) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x38) = 0;
}

void main_0207e05c_usa_m2c_stackargs_sweep_sp2p4_natural(s32 arg0) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r1 != NULL) {
        M2C_FIELD(temp_r1, s32 *, 0x38) = arg0;
    }
}

u32 main_0207e858_usa_m2c_stackargs_sweep_sp2p4_byte(s16 *arg0, u32 arg1) {
    s16 *temp_r0_2;
    u32 temp_r0;
    u32 temp_r1;
    u32 temp_r4;
    void *temp_r5;

    temp_r5 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r5 != NULL) {
        temp_r4 = M2C_FIELD(temp_r5, u32 *, 0x60);
        if (temp_r4 != 0) {
            temp_r0 = target_0207e784(M2C_FIELD(temp_r5, s16 **, 0x5C), temp_r4, arg0, arg1);
            temp_r1 = M2C_FIELD(temp_r5, u32 *, 0x60);
            if (temp_r0 < temp_r1) {
                temp_r0_2 = M2C_FIELD(temp_r5, s16 **, 0x5C);
                MemMove((u32) temp_r0_2, (u32) (((void *)temp_r0_2) + temp_r0), temp_r1 - temp_r0);
                M2C_FIELD(temp_r5, u32 *, 0x60) = (u32) (M2C_FIELD(temp_r5, u32 *, 0x60) - temp_r0);
                return 0U;
            }
            M2C_FIELD(temp_r5, u32 *, 0x60) = 0U;
            return temp_r0 - temp_r1;
        }
        return target_0207e784(arg0, arg1, NULL, 0U);
    }
    return 0U;
}

s32 main_0207e8f0_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    s32 temp_r1;
    u8 temp_r0_2;
    void *temp_r0;

    temp_r0 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r0 != NULL) {
        if (M2C_FIELD(temp_r0, u8 *, 9) != 0) {
            return target_02082980(temp_r0);
        }
        temp_r1 = M2C_FIELD(temp_r0, s32 *, 0x44);
        if ((temp_r1 != 0) || (temp_r0_2 = M2C_FIELD(temp_r0, u8 *, 8), (temp_r0_2 == 4)) || ((u32) (u8) (temp_r0_2 + 0xF6) <= 1U)) {
            return temp_r1;
        }
        return -1;
    }
    return 0;
}

void main_0207e960_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    u32 temp_r1;
    void *temp_r4;

    temp_r4 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r4 != NULL) {
        temp_r1 = M2C_FIELD(temp_r4, u32 *, 0x60);
        if (temp_r1 != 0) {
            target_0207e784(M2C_FIELD(temp_r4, s16 **, 0x5C), temp_r1, NULL, 0U);
            M2C_FIELD(temp_r4, u32 *, 0x60) = 0U;
        }
    }
}

