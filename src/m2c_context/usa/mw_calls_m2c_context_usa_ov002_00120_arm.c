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


 target_0200ea20();
 target_02011960();
 target_02041238();
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2bdc;
extern s32 target_021a2c04;
extern s32 target_021a2cc4;

void ov002_021e73a0_usa_context(s32 arg0) {
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r1;

    temp_r5 = M2C_FIELD(&target_021cad24, s32 *, 0xB10);
    target_0200ea20(arg0 + 0x12854, 1);
    target_02041238(arg0 + 0x12854, target_021a2c04, &target_021a5d24, temp_r5, 1U);
    if (target_021a2bdc == 3) {
        temp_r5_2 = M2C_FIELD((((target_021a2cc4 + 0xA) * 0x170) + arg0), s16 *, 0x927C) - 0xCA;
        if ((temp_r5_2 >= 0) && (temp_r5_2 < 3)) {
            target_0200ea20(arg0 + 0x15ED0, 1);
            target_02011960(arg0 + 0x15ED0, 0, temp_r5_2);
        } else {
            target_0200ea20(arg0 + 0x15ED0, 0);
        }
        if (temp_r5_2 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        target_0200ea20(arg0 + 0x16040, var_r1);
        return;
    }
    target_0200ea20(arg0 + 0x15ED0, 0);
    target_0200ea20(arg0 + 0x16040, 0);
}

