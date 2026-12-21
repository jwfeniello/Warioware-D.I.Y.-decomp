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


 target_0200aacc_a1000();
 target_0200d3d8();
 target_0200eafc_a1001();
 target_0202c010();
extern M2C_UNK target_021a2d24;



void ov005_02202ef0_eur_family(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    s16 var_r1;
    s32 temp_r4;

    temp_r4 = (arg1 * 0x170) + (arg0 + 0x285f0);
    target_0200eafc_a1001(temp_r4, 1);
    M2C_FIELD(temp_r4, s16 *, 0x14) = (s16) ((M2C_FIELD(arg2, s16 *, 0x14) + M2C_FIELD(arg2, u16 *, 0x1A)) - 1);
    M2C_FIELD(temp_r4, s16 *, 0x16) = (s16) ((M2C_FIELD(arg2, s16 *, 0x16) - M2C_FIELD(arg2, u16 *, 0x1C)) + 6);
    if (arg3 != 0) {
        var_r1 = 0xA9;
    } else {
        var_r1 = 0xA8;
    }
    target_0200aacc_a1000(temp_r4 + 0xC8, var_r1);
}
