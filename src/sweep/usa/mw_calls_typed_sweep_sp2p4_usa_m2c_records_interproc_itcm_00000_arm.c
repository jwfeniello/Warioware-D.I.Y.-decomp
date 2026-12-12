/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCanvasPixel itcm_01ff8a38_usa_m2c_records_interproc_sweep_sp2p4_natural
#define GetTilePixelAddress target_020080c8
/* NAMES END */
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

struct Data_GetCanvasPixel_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_GetTilePixelAddress_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
u8 * GetTilePixelAddress(struct Data_GetTilePixelAddress_arg0 *, s32, s32);

s32 GetCanvasPixel(struct Data_GetCanvasPixel_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;
    u8 *temp_r0;
    u8 temp_r0_2;

    if (arg1 < (s32) arg0->field_18) {
        return 0;
    }
    if (arg1 >= (s32) arg0->field_1c) {
        return 0;
    }
    if (arg2 < (s32) arg0->field_20) {
        return 0;
    }
    if (arg2 >= (s32) arg0->field_24) {
        return 0;
    }
    temp_r0 = GetTilePixelAddress((struct Data_GetTilePixelAddress_arg0 *) arg0, arg1, arg2);
    if (arg0->field_14 == 0) {
        temp_r0_2 = *temp_r0;
        if (arg1 & 1) {
            var_r0 = (s32) temp_r0_2 >> 4;
        } else {
            var_r0 = temp_r0_2 & 0xF;
        }
        return var_r0;
    }
    return (s32) *temp_r0;
}

