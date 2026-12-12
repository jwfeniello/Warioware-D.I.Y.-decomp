/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadIfNotDone target_020933e0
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
extern M2C_UNK target_0224f760;
extern M2C_UNK target_0224f770;
extern M2C_UNK target_0224f78c;
extern M2C_UNK target_0224f7ac;
extern s8 *target_02252768;
s32 WakeThreadIfNotDone(void *);
s32 target_0220ff60(void);
s32 target_0220ffec(void);
void target_02211430(void *);
void target_02211974(s8 *);

void ov030_02212640_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    M2C_UNK (*temp_r4)(M2C_UNK *, s8 *, M2C_UNK);
    s8 *temp_r1;
    s8 *temp_r1_2;

    temp_r4 = M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), M2C_UNK (**)(M2C_UNK *, s8 *, M2C_UNK), 0x110C);
    if (M2C_FIELD(&target_02252768, s8 **, 0x14) != NULL) {
        target_02211974(M2C_FIELD(&target_02252768, s8 **, 0x14));
        temp_r4(&target_0224f760, M2C_FIELD(&target_02252768, s8 **, 0x14), 0);
        M2C_FIELD(&target_02252768, s8 **, 0x14) = NULL;
    }
    target_0220ffec();
    if (M2C_FIELD(&target_02252768, s8 **, 0) == NULL) {
        return;
    }
    temp_r1 = M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1114);
    if (temp_r1 != NULL) {
        temp_r4(&target_0224f770, temp_r1, 0);
        M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1114) = NULL;
    }
    temp_r1_2 = M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1118);
    if (temp_r1_2 != NULL) {
        temp_r4(&target_0224f78c, temp_r1_2, 0);
        M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s8 **, 0x1118) = NULL;
    }
    temp_r4(&target_0224f7ac, M2C_FIELD(&target_02252768, s8 **, 0), 0);
    M2C_FIELD(&target_02252768, s8 **, 0) = NULL;
}

void ov030_02212738_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(&target_02252768, s8 **, 0) == NULL) {
        return;
    }
    if (M2C_FIELD(&target_02252768, void **, 0x14) != NULL) {
        target_02211430(M2C_FIELD(&target_02252768, void **, 0x14));
    }
    target_0220ff60();
    if (M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s32 *, 0x1188) != 0) {
        WakeThreadIfNotDone(M2C_FIELD(&target_02252768, s8 **, 0) + 0x111C);
    }
    M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s32 *, 0x1004) = -7;
}

