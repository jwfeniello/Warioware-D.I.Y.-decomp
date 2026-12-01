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


 target_02005ba4();
 target_0200aa2c();
 target_020386ec();
 target_020387d4();
 target_020388fc();
 target_0203a2dc();
 target_02095568();
 target_021dea80();
 target_021deda0();
 target_021dedfc();
 target_021e1528();
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2cd4;
extern unsigned char target_021b8e24;
extern s32 target_01ff8024();
extern s32 target_0200c3cc();
extern s32 target_02032274();
extern s32 target_020b4174();
extern s32 target_021a2c24;
extern s32 target_021b5d24;
extern s32 target_021e2330();
extern s32 target_021e268c();

s32 ov014_021e2554_usa_cache_types(s32 arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 4)) {
        return 0;
    }
    target_02095568(0, target_02032274((s32) &target_021b5d24, arg1), 0xC00U);
    *(&target_021b8e24 + arg1) = 0;
    return 1;
}
