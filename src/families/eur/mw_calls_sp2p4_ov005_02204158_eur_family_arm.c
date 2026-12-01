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


 target_022041fc_a1000();



void ov005_02204158_eur_family(void *arg0, s8 arg1, s8 arg2) {
    s32 var_r1;

    M2C_FIELD(arg0, s8 *, 0x299c0) = arg1;
    M2C_FIELD(arg0, s8 *, 0x299c1) = arg2;
    M2C_FIELD(arg0, s32 *, 0x299c4) = -1;
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x3734) << 0x1C) >> 0x1F) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_022041fc_a1000(arg0, var_r1);
    M2C_FIELD(arg0, s8 *, 0x299c2) = 1;
}
