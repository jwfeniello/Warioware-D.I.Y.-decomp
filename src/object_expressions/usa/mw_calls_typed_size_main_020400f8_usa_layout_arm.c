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


extern s32 target_021a5d24;
void target_0200aa2c(void *, s16);
void target_0200ea20(void *, s32);
void target_0203029c(s32);
void target_02031fa4(M2C_UNK *);
void target_02032160(void *);
void target_020401b0(void *);

void main_020400f8_usa_layout(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[232];
        u8 field_e8;
        u8 reserved_e9[38331];
        u8 field_96a4;
        u8 reserved_96a5[735];
        s32 field_9984;
        u8 reserved_9988[16];
        s32 field_9998;
    };

    s32 temp_r0;
    s32 temp_r3;
    s32 var_r4;

    target_020401b0(arg0);
    var_r4 = 0;
    do {
        temp_r3 = var_r4 * 0x174;
        if ((((struct ObjectFields *)arg0)->field_9998 * 0x12) == M2C_FIELD((arg0 + temp_r3), u8 *, 0x1A4)) {
            target_0200aa2c(((u8 *)&((struct ObjectFields *)arg0)->field_e8) + temp_r3 + 0xC8, -1);
        }
        var_r4 += 1;
    } while (var_r4 < 0x5B);
    target_0200ea20(((u8 *)&((struct ObjectFields *)arg0)->field_96a4), 0);
    temp_r0 = ((struct ObjectFields *)arg0)->field_9984;
    switch (temp_r0) {
    case 0:
        target_0203029c((s32) &target_021a5d24);
        return;
    case 1:
        target_02031fa4(&target_021a5d24);
        return;
    case 2:
        target_02032160(&target_021a5d24);
        return;
    }
}

