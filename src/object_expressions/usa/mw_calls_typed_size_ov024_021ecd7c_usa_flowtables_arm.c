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


M2C_UNK target_0200aa6c();
M2C_UNK target_021ef180();
M2C_UNK target_021ef200();
M2C_UNK target_021ef2e0();
M2C_UNK target_021ef5f8();
M2C_UNK target_021ef77c();
M2C_UNK target_021ef7e8();
extern M2C_UNK target_021ef958;
extern M2C_UNK target_021ef95c;
extern M2C_UNK target_021ef960;
extern M2C_UNK target_021ef964;
extern M2C_UNK target_021ef968;
s16 target_021ef6ec();
s32 target_0200c4b8();
s32 target_0200c4e8();
void target_021ef100();

void ov024_021ecd7c_usa_flowtables(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 >= 0x10) {
        target_0200aa6c(arg0 + 0x43280, target_021ef6ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 9) {
        target_0200aa6c(arg0 + 0x43280, target_021ef6ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 1));
    }
    if (temp_r4 <= 0xF) {
        M2C_FIELD(arg0, s32 *, 0x44758) = target_0200c4b8(temp_r4, 0, 0xF, 0x280000, 0x1A0000);
    } else if (temp_r4 <= 0x2D) {
        target_021ef7e8(arg0, 0x11, 9);
    } else {
        M2C_FIELD(arg0, s32 *, 0x44758) = target_0200c4e8(temp_r4, 0x2D, 0x69, 0x1A0000, -0x80000);
        target_021ef7e8(arg0, 9, 9);
    }
    target_021ef77c(arg0, (s32) M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC);
    M2C_FIELD(arg0, s32 *, 0x44748) = target_0200c4b8(temp_r4, 1, 0x69, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    var_r3 = 0;
    while (var_r3 < 4) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021ef958 + (temp_r5))) {
            target_021ef100(arg0, *(u32 *)((u8 *)&target_021ef95c + (temp_r5)));
            target_021ef200(arg0, *(u32 *)((u8 *)&target_021ef960 + (temp_r5)));
            target_021ef180(arg0, *(u32 *)((u8 *)&target_021ef964 + (temp_r5)));
            target_021ef2e0(arg0, *(u32 *)((u8 *)&target_021ef968 + (temp_r5)));
            target_021ef5f8(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

