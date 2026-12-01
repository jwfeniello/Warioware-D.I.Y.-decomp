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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021ef900;
extern M2C_UNK target_021ef908;
extern M2C_UNK target_021efd40;
extern M2C_UNK target_021efd44;
extern M2C_UNK target_021efd48;
extern M2C_UNK target_021efd4c;
extern M2C_UNK target_021efd50;
extern M2C_UNK target_021efe58;
extern M2C_UNK target_021efe5c;
extern M2C_UNK target_021efe60;
extern M2C_UNK target_021efe64;
extern M2C_UNK target_021efe68;
extern M2C_UNK target_021f04a8;
extern M2C_UNK target_021f04b0;
extern M2C_UNK target_021f04b8;
extern M2C_UNK target_021f04c4;
extern M2C_UNK target_021f04e0;
extern M2C_UNK target_021f0520;
extern M2C_UNK target_021f0540;
extern M2C_UNK target_021f0584;
extern M2C_UNK target_021f05d0;
extern M2C_UNK target_021f122c;
extern M2C_UNK target_021f12c8;
extern s32 target_01ff82f0();
extern s32 target_01ff8398();
extern s32 target_01ff8540();
extern s32 target_01ff87cc();
extern s32 target_0200136c();
extern s32 target_0200274c();
extern s32 target_02005b84();
extern s32 target_02005ba4();
extern s32 target_02005bb0();
extern s32 target_0200604c();
extern s32 target_02007b0c();
extern s32 target_02007eb0();
extern s32 target_02008e20();
extern s32 target_02008ec0();
extern s32 target_0200906c();
extern s32 target_02009380();
extern s32 target_0200aa2c();
extern s32 target_0200aa6c();
extern s32 target_0200b1c0();
extern s32 target_0200b288();
extern s32 target_0200b2f4();
extern s32 target_0200b360();
extern s32 target_0200b3cc();
extern s32 target_0200c3cc();
extern s32 target_0200d75c();
extern s32 target_0200d78c();
extern s32 target_0200d7bc();
extern s32 target_0200d814();
extern s32 target_0200ea20();
extern s32 target_020123a0();
extern s32 target_020b3f68();
extern s32 target_020c0b70;
extern s32 target_021a2760;
extern s32 target_021e41c4();
extern s32 target_021e42ec();
extern s32 target_021ef100();
extern s32 target_021ef180();
extern s32 target_021ef200();
extern s32 target_021ef2e0();
extern s32 target_021ef3c0();
extern s32 target_021ef448();
extern s32 target_021ef4d0();
extern s32 target_021ef564();
extern s32 target_021ef5f8();
extern s32 target_021ef674();
extern s32 target_021ef6ec();
extern s32 target_021ef748();
extern s32 target_021ef77c();
extern s32 target_021ef7e8();
extern s32 target_021f17a8;
extern s32 target_021f17b4;
extern s32 target_021f17c4;
extern s32 target_021f17d4;
extern s32 target_021f17e8;
extern s32 target_021f17f8;
extern u32 target_021f2df0;
extern u32 target_0221a378;
extern u32 target_0221a810;
extern u32 target_0221abb4;
extern u32 target_0221bd2c;
extern u32 target_0221fcd4;
extern u32 target_0222018c;

void ov024_021ec920_usa_recovered_operation(void *arg0) {
    s32 fixedValue;
    s32 temp_r2;
    s32 var_r8;

    target_0200aa2c(arg0 + 0x43280, target_021ef6ec((s32) arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 0));
    M2C_FIELD(arg0, s32 *, 0x432B4) = target_020b3f68(target_020c0b70 << 0xC, 0x78);
    target_0200ea20(arg0 + 0x431B8, 1);
    temp_r2 = M2C_FIELD(arg0, s32 *, 0x44748);
    M2C_FIELD(arg0, s32 *, 0x4474C) = temp_r2;
    M2C_FIELD(arg0, s32 *, 0x44750) = (s32) (temp_r2 + 0x154000);
    fixedValue = 0x280000;
    M2C_FIELD(arg0, s32 *, 0x44758) = fixedValue;
    target_021ef77c(arg0, (M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC));
    target_021ef7e8(arg0, 0x10, 9);
    target_021ef674(arg0, 1);
    var_r8 = 0;
    do {
        target_0200ea20((void *) ((var_r8 * 0x170) + (s32) (arg0 + 0x438E8)), 1);
        var_r8 += 1;
    } while (var_r8 < 4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x190) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 1;
    target_02005ba4(arg0 + 0x462FC, 0x247);
    target_021e42ec(arg0, arg0 + 0x462FC);
}
