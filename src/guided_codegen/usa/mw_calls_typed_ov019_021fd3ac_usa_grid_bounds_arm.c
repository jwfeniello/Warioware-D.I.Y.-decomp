/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SnapEditorRegionToGrid ov019_021fd3ac_usa_grid_bounds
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

struct Data_func_ov019_021fd3ac_arg0 {
    u8 padding_0[178222];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
};

void SnapEditorRegionToGrid(struct Data_func_ov019_021fd3ac_arg0 *arg0) {
    s16 temp_r1;
    s16 temp_r2;
    s16 temp_r1_2;
    s16 temp_r2_2;
    s16 temp_r2_3;
    s16 temp_r2_4;
    s16 temp_r3;
    s16 temp_r3_2;

    temp_r3 = arg0->field_2b832;
    temp_r2 = arg0->field_2b82e;
    if ((s32) temp_r2 < (s32) temp_r3) {
        arg0->field_2b82e = (temp_r2 + 4) & ~7;
        arg0->field_2b832 = (arg0->field_2b832 + 5) & ~7;
        if (arg0->field_2b82e != arg0->field_2b832) {
            arg0->field_2b832--;
        }
    } else if ((s32) temp_r2 > (s32) temp_r3) {
        arg0->field_2b82e = (temp_r2 + 5) & ~7;
        arg0->field_2b832 = (arg0->field_2b832 + 4) & ~7;
        temp_r3_2 = arg0->field_2b82e;
        if (temp_r3_2 != arg0->field_2b832) {
            arg0->field_2b82e = temp_r3_2 - 1;
        }
    } else {
        arg0->field_2b82e = (temp_r2 + 4) & ~7;
        arg0->field_2b832 = (arg0->field_2b832 + 4) & ~7;
    }
    temp_r2_3 = arg0->field_2b834;
    temp_r1 = arg0->field_2b830;
    if ((s32) temp_r1 < (s32) temp_r2_3) {
        arg0->field_2b830 = (temp_r1 + 4) & ~7;
        arg0->field_2b834 = (arg0->field_2b834 + 5) & ~7;
        if (arg0->field_2b830 != arg0->field_2b834) {
            arg0->field_2b834--;
        }
        return;
    }
    if ((s32) temp_r1 > (s32) temp_r2_3) {
        arg0->field_2b830 = (temp_r1 + 5) & ~7;
        arg0->field_2b834 = (arg0->field_2b834 + 4) & ~7;
        temp_r2_4 = arg0->field_2b830;
        if (temp_r2_4 != arg0->field_2b834) {
            arg0->field_2b830 = temp_r2_4 - 1;
        }
        return;
    }
    arg0->field_2b830 = (temp_r1 + 4) & ~7;
    arg0->field_2b834 = (arg0->field_2b834 + 4) & ~7;
}
