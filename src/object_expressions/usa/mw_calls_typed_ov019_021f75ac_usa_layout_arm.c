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


M2C_UNK target_01ff87fc();
M2C_UNK target_0200d49c();
M2C_UNK target_021fd270();
s32 target_0200aa84();
s32 target_0202d690();
u32 target_021e389c();

void ov019_021f75ac_usa_layout(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[60892];
        u8 field_eddc;
        u8 reserved_eddd[117263];
        s32 field_2b7ec;
    };

    u32 temp_r5;

    if (target_021e389c(target_0202d690((((struct ObjectFields *)arg0)->field_2b7ec * 0xC) + (arg0 + 0x2B7A0), 0, 4), 0, 7) != 1) {
        return;
    }
    temp_r5 = target_021e389c(target_0202d690((((struct ObjectFields *)arg0)->field_2b7ec * 0xC) + (s32) (arg0 + 0x2B7A0), 4, 4), 0, 5);
    target_01ff87fc(arg0 + 0x2550, 0x28, (temp_r5 + 0x17) * 0x280, target_0200aa84(arg0 + 0xEE78) << 7, 0x280);
    target_021fd270(arg0, 0, 1);
    target_0200d49c(arg0 + 0xEDD4);
    ((struct ObjectFields *)arg0)->field_eddc = (u8) ((((struct ObjectFields *)arg0)->field_eddc & ~1) | 1);
}

