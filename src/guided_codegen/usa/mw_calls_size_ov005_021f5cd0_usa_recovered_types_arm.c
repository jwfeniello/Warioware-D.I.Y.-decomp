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


 target_02005bb0();
 target_02005f8c();
 target_020387d4();
 target_021effe0();
 target_021f5310();
 target_021f5a68();
 target_021fbcd8();
 target_021fc004();
 target_0220185c();
 target_0220193c();
 target_0220276c();
 target_02202800();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_02203aec;
extern M2C_UNK target_02205760;
extern M2C_UNK target_02205da0;
extern M2C_UNK target_02205db0;
extern M2C_UNK target_02205db8;
extern M2C_UNK target_02205df0;
extern M2C_UNK target_02206298;
extern M2C_UNK target_02206338;
extern s32 target_021f5b68();
extern s32 target_021f5cd0();
extern s32 target_021fc1f4();
extern s32 target_022013c0();
extern s8 *target_021a2b90;

s32 ov005_021f5cd0_usa_recovered_types(void *arg0, s32 arg1) {
    s32 temp_r2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s8 *temp_r3;

    temp_r2 = M2C_FIELD(target_021a2b90, s32 *, 0xF64);
    temp_r3 = target_021a2b90 + 0xF64;
    switch (temp_r2) {
    case 0:
        if (M2C_FIELD(&temp_r3[arg1], u8 *, 0x7CB8) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    case 1:
        if (M2C_FIELD(&temp_r3[arg1], u8 *, 0xE966) != 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        return var_r0_2;
    case 2:
        if (M2C_FIELD(((u8 *)((M2C_FIELD(temp_r3, s32 *, 0x30) * 0x30) + (s32) temp_r3) + arg1), u8 *, 0x14BC4) != 0) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        return var_r0_3;
    default:
        return 0;
    }
}
