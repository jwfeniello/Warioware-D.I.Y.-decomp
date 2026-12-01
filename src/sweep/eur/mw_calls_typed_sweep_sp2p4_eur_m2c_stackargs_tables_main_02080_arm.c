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
extern M2C_UNK target_020b9394;
extern M2C_UNK target_020b93b0;
extern M2C_UNK target_020b93b4;
extern M2C_UNK target_021a180c;
extern M2C_UNK target_021a1834;
extern s32 target_020c39f8;
extern s32 target_021a17d0;
extern s32 target_021a1820;
void target_0200136c(M2C_UNK *);
void target_02008ec0(void *, u16);
void target_02009420(void *, M2C_UNK *, s32, s32);
void target_02009674(void *, s32);

void main_0204ff3c_eur_m2c_stackargs_tables_sweep_sp2p4_array2(void *arg0, u32 arg1, u8 arg2, u8 arg3) {
    M2C_UNK *var_r4;
    s32 *var_r1;
    s32 *var_r6;
    s32 temp_r6;

    target_0200136c(&target_020c39f8);
    if (arg1 != 0) {
        var_r4 = &target_021a1834;
        var_r6 = &target_021a1820;
    } else {
        var_r4 = &target_021a180c;
        var_r6 = &target_021a17d0;
    }
    if ((arg2 == 0) || ((u32) arg2 > 2U)) {
        target_02008ec0(var_r4, 0U);
        if (arg1 != 0) {
            var_r1 = M2C_FIELD(&target_020b9394, s32 **, 8);
        } else {
            var_r1 = M2C_FIELD(&target_020b9394, s32 **, 0);
        }
        target_02009420(var_r6, var_r1, 0, 0);
        return;
    }
    target_02009420(var_r6, M2C_FIELD(&target_020b9394, s32 **, 4), 0, 0);
    target_0200136c(&target_020c39f8);
    temp_r6 = (arg2 - 1) * 0xC;
    target_02009420(var_r4, *(u32 *)((u8 *)&target_020b93b0 + (temp_r6)), 0, 0);
    if (*(s16 *)((u8 *)&target_020b93b4 + (temp_r6)) != -1) {
        return;
    }
    target_02009674(var_r4, (s32) arg3);
}

