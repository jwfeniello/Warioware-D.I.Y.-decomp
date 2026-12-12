/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Sleep target_020936b0
#define ProcessWdsInfo target_0220f920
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
M2C_UNK target_0220fc58();
M2C_UNK target_0220fc74();
extern M2C_UNK target_02252850;
extern s32 OS_Sleep();
extern s32 target_0220c66c();
u32 ProcessWdsInfo();

s32 ov030_02216230_usa_m2c_verified_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(&target_02252850, void **, 4) == NULL) {
        return (s32) &target_02252850;
    }
    if (M2C_FIELD(M2C_FIELD(&target_02252850, void **, 4), u16 *, 4) == 1) {
        if (M2C_FIELD(M2C_FIELD(&target_02252850, void **, 4), s32 *, 0x10) == 1) {
            target_0220fc58();
            do {

            } while ((u32) (ProcessWdsInfo() - 2) > 2U);
            target_0220fc74();
        }
        M2C_FIELD(&target_02252850, void **, 4) = NULL;
        return (s32) &target_02252850;
    }
    if (target_0220c66c() == 0) {
        do {
            OS_Sleep(0xAU);
        } while (target_0220c66c() == 0);
    }
    M2C_FIELD(&target_02252850, void **, 4) = NULL;
    return (s32) &target_02252850;
}

