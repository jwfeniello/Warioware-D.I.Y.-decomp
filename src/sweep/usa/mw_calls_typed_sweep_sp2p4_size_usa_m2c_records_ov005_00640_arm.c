/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSelectionPreview ov005_021fd0f4_usa_m2c_records_sweep_sp2p4_natural_s
#define SetTransferSelectionPreview target_02201e48
#define SetTransferSelectionControlVisibility target_02201cac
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

struct Data_func_ov005_021fd0f4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[165];
    u8 field_25f7;
    u32 field_25f8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void SetTransferSelectionControlVisibility(void *, s32, s32);
void SetTransferSelectionPreview(void *, s32, s32, u32);

void UpdateTransferSelectionPreview(struct Data_func_ov005_021fd0f4_arg0 *arg0) {
    s32 var_r5;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x22B84) >= 0) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    arg0->field_25f7 = 0;
    arg0->field_25f8 = 0x14;
    arg0->field_2551 = 0;
    if (var_r5 == 0) {
        arg0->field_2551 = 1;
    }
    SetTransferSelectionControlVisibility(arg0, 0, 0);
    SetTransferSelectionPreview(arg0, 0, var_r5, 0U);
    if (var_r5 != 0) {
        SetTransferSelectionPreview(arg0, 1, 0, 0U);
    }
    M2C_FIELD(arg0, s8 *, 0x28E12) = 0;
    if (arg0->field_2551 == 0) {
        M2C_FIELD(arg0, u8 *, 0x4A24) = (u8) (M2C_FIELD(arg0, u8 *, 0x4A24) | 0x80);
    }
}

