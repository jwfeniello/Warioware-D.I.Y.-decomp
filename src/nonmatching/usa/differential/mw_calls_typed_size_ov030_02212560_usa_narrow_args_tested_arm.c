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

struct Data_func_02093bcc_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
extern M2C_UNK target_0224f73c;
extern M2C_UNK target_0224f750;
extern M2C_UNK target_02252768;
void target_02093bcc(struct Data_func_02093bcc_arg0 *);
void target_0209561c(u32, s32, u32);
void target_022127f8(void);

s32 ov030_02212560_usa_narrow_args(u32 *arg0) {
    s32 temp_r0_2;
    u32 temp_r0;
    u32 temp_r4;
    void *temp_r3;

    temp_r4 = M2C_FIELD(arg0, u32 *, 0);
    if (M2C_FIELD(&target_02252768, u32 *, 0) != 0) {
        return 4;
    }
    temp_r0 = ((u32 (*)(M2C_UNK *, s32)) temp_r4)(&target_0224f73c, 0x11F4);
    M2C_FIELD(&target_02252768, u32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        return 4;
    }
    target_0209561c(temp_r0, 0, 0x11F4U);
    M2C_FIELD(M2C_FIELD(&target_02252768, u32 *, 0), s32 *, 0x1004) = 0xFFFE7961;
    temp_r3 = M2C_FIELD(&target_02252768, u32 *, 0) + 0x1108;
    M2C_FIELD(M2C_FIELD(&target_02252768, u32 *, 0), u32 *, 0x1108) = (u32) M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(temp_r3, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(temp_r3, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 8);
    if (M2C_FIELD(&target_02252768, s32 *, 0x14) != 0) {
        return 4;
    }
    temp_r0_2 = ((s32 (*)(M2C_UNK *, s32)) temp_r4)(&target_0224f750, 0x1C14);
    M2C_FIELD(&target_02252768, s32 *, 0x14) = temp_r0_2;
    if (temp_r0_2 == 0) {
        return 4;
    }
    M2C_FIELD(&target_02252768, s32 *, 4) = 0;
    target_02093bcc(M2C_FIELD(&target_02252768, u32 *, 0) + 0x11DC);
    target_022127f8();
    return 0;
}

