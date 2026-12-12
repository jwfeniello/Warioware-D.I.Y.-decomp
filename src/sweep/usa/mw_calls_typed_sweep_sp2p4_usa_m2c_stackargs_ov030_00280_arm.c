/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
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
extern M2C_UNK target_02252a08;
s32 target_0205dd50(s32 **, s32);
s32 target_0205ddc8(s32 **, s32);
s32 target_02215b6c(s32, s32);
s32 target_02215c0c(s32, s32, s32);
s32 target_02218530(void);
s32 target_02218df8(void);
s32 target_02245634(void *, void *);
void MemFill32_0209561c(u32, s32, u32);
void target_0221997c(void);

s32 ov030_02218f98_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && ((u32) (u8) (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1E) + 0xFF) <= 1U)) {
        return 0;
    }
    return 1;
}

void ov030_02218fcc_usa_m2c_stackargs_sweep_sp2p4_natural(s32 *arg0) {
    s32 temp_r0;

    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && (target_02218df8() != 0) && (target_02218530() != 0)) {
        temp_r0 = target_02245634((void *) target_02218530(), arg0);
        if ((temp_r0 != 0) && (temp_r0 != -1)) {
            if (target_0205dd50(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 ***, 4), temp_r0) != 0) {
                target_0205ddc8(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 ***, 4), temp_r0);
            }
        }
    }
    MemFill32_0209561c((u32) arg0, 0, 0xCU);
}

s32 ov030_02219060_usa_m2c_stackargs_sweep_sp2p4_natural(s32 *arg0, u8 *arg1) {
    if (M2C_FIELD(&target_02252a08, void **, 0xC) == NULL) {
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 **, 0x44) = arg0;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 **, 0x48) = arg1;
    return 1;
}

void ov030_02219534_usa_m2c_stackargs_sweep_sp2p4_natural(u32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r1;

    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && (arg0 != 0)) {
        target_02215b6c((s32) arg0, arg1);
        temp_r0 = M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0);
        if ((temp_r0 != 0) && (temp_r0 != 2)) {
            temp_r1 = M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x5C);
            if (temp_r1 != 0) {
                target_02215c0c(4, temp_r1, 0);
                M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x5C) = 0;
            }
            M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(u32, u8, s32), 0x2C)(arg0, M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1D), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x30));
        }
        target_0221997c();
    }
}

