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


M2C_UNK target_0200aa2c();
M2C_UNK target_0200aa6c();
M2C_UNK target_0200ea20();
M2C_UNK target_021ef180();
M2C_UNK target_021ef200();
M2C_UNK target_021ef2e0();
M2C_UNK target_021ef5f8();
extern M2C_UNK target_021ef958;
extern M2C_UNK target_021ef960;
extern M2C_UNK target_021ef968;
s16 target_021ef6ec();
s32 target_0200c4b8();
s32 target_0200c4e8();
s32 target_0200c558();
void target_021ef100();

void ov024_021ed560_usa_compiler_levels(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;
    s32 var_r9;
    s32 var_r9_2;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 > 0xE1) {
        var_r9 = 0;
        do {
            target_0200ea20((void *) ((var_r9 * 0x170) + (arg0 + 0x44188)), 0);
            var_r9 += 1;
        } while (var_r9 < 2);
    } else if (temp_r4 > 0xDC) {
        target_0200aa2c(arg0 + 0x44250, 0xA);
        target_0200aa2c(arg0 + 0x443C0, 0xA);
        M2C_FIELD(arg0, s16 *, 0x4419C) = 0x80;
        M2C_FIELD(arg0, s16 *, 0x4419E) = 0x32;
        M2C_FIELD(arg0, s16 *, 0x4430C) = 0x80;
        M2C_FIELD(arg0, s16 *, 0x4430E) = 0x132;
    } else if (temp_r4 > 0x23) {
        target_0200aa2c(arg0 + 0x44250, 0xB);
        target_0200aa2c(arg0 + 0x443C0, 0xB);
        M2C_FIELD(arg0, s16 *, 0x4419C) = 0x80;
        M2C_FIELD(arg0, s16 *, 0x4419E) = 0x28;
        M2C_FIELD(arg0, s16 *, 0x4430C) = 0x80;
        M2C_FIELD(arg0, s16 *, 0x4430E) = 0x128;
    } else if (temp_r4 > 0x1E) {
        var_r9_2 = 0;
        do {
            target_0200ea20((void *) ((var_r9_2 * 0x170) + (s32) (arg0 + 0x44188)), 1);
            var_r9_2 += 1;
        } while (var_r9_2 < 2);
    }
    if (temp_r4 >= 0xE2) {
        M2C_FIELD(arg0, s16 *, 0x4447C) = (s16) target_0200c4e8(temp_r4, 0xE2, 0xF0, 0x80, -0x80);
    } else if ((temp_r4 < 0x27) && (temp_r4 >= 0x1F)) {
        M2C_FIELD(arg0, s16 *, 0x4447C) = (s16) target_0200c558(temp_r4, 0x1F, 0x26, 0x180, 0x80);
        target_0200ea20(arg0 + 0x44468, 1);
    }
    if (temp_r4 >= 0xE2) {
        target_0200aa6c(arg0 + 0x43280, target_021ef6ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 0));
    } else if (temp_r4 >= 0x1F) {
        target_0200aa6c(arg0 + 0x43280, target_021ef6ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 0x1A) {
        target_0200aa6c(arg0 + 0x43280, target_021ef6ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 3));
    }
    M2C_FIELD(arg0, s32 *, 0x44748) = target_0200c4b8(temp_r4, 0, 0xF0, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    for (var_r3 = 0; var_r3 < 4; var_r3 += 1) {
    temp_r5 = var_r3 * 0x14;
    if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021ef958 + (temp_r5))) {
        target_021ef100(arg0, -1);
        target_021ef200(arg0, *(u32 *)((u8 *)&target_021ef960 + (temp_r5)));
        target_021ef180(arg0, -1);
        target_021ef2e0(arg0, *(u32 *)((u8 *)&target_021ef968 + (temp_r5)));
        target_021ef5f8(arg0, 1);
        return;
    }
    }
    return;
}

