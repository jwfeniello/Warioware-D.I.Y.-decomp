/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NudgeEditorObjectPositionWithDpad ov019_021eb648_usa_recovered_types
#define ClampS16_021eb858 target_021eb858
#define SetEditorObjectPositionClamped target_021fb9cc
#define UpdatePopupSideArrows target_021fc800
#define ResetEditorDragCursor target_022011e0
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

struct Data_func_ov019_021eb648_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[3159];
    u8 field_cb0;
    u8 padding_cb1[124823];
    u8 field_1f448;
    u8 padding_1f449[50143];
    s32 field_2b828;
    u8 padding_2b82c[2];
    s16 field_2b82e;
    s16 field_2b830;
    u8 padding_2b832[34];
    u8 field_2b854;
};
struct Data_func_ov019_021eb648_arg1 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021fb9cc_arg0 {
    u8 padding_0[10724];
    u8 field_29e4;
    u8 padding_29e5[117539];
    u32 field_1f508;
    u8 padding_1f50c[49700];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[136];
    u32 field_2b7f4;
    u8 padding_2b7f8[54];
    s16 field_2b82e;
    s16 field_2b830;
};
struct Data_func_ov019_022011e0_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[2207];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
};
extern M2C_UNK target_020c975c;
void ClampS16_021eb858(s16 *, s32, s16);
void SetEditorObjectPositionClamped(struct Data_func_ov019_021fb9cc_arg0 *, s16, s16, s32);
void UpdatePopupSideArrows(void *);
void ResetEditorDragCursor(struct Data_func_ov019_022011e0_arg0 *, s32);

void NudgeEditorObjectPositionWithDpad(struct Data_func_ov019_021eb648_arg0 *arg0, struct Data_func_ov019_021eb648_arg1 *arg1) {
    s32 temp_r1_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r1;
    s32 var_r1_2;
    u8 temp_r1;

    if (arg0->field_2b854 != 0) {
        return;
    }
    if (((u32) (arg0->field_58 << 0x18) >> 0x1F) != 0) {
        return;
    }
    temp_r1 = arg1->field_20;
    if (((struct { unsigned char : 7; unsigned char flag : 1; } *)&arg1->field_20)->flag != 0) {
        return;
    }
    if (((struct { unsigned char : 3; unsigned char flag : 1; } *)&arg1->field_20)->flag == 0) {
        return;
    }
    temp_r1_2 = arg0->field_2b828;
    if (temp_r1_2 < 0x78) {
        arg0->field_2b828 = temp_r1_2 + 1;
    }
    if (arg0->field_2b828 == 0x78) {
        if (((u32) (arg0->field_1f448 << 0x1C) >> 0x1F) == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        ResetEditorDragCursor((struct Data_func_ov019_022011e0_arg0 *) arg0, var_r1);
    }
    if (((u32) (arg1->field_21 << 0x19) >> 0x1F) != 0) {
        SetEditorObjectPositionClamped((struct Data_func_ov019_021fb9cc_arg0 *) arg0, arg0->field_2b82e, arg0->field_2b830, 0);
        return;
    }
    if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
        var_r1_2 = M2C_FIELD(&target_020c975c, s32 *, 8);
    } else {
        var_r1_2 = 0;
    }
    if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
        var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
    } else {
        var_r0 = 0;
    }
    if (var_r0 & 0x300) {
        var_r0_2 = 8;
    } else {
        var_r0_2 = 1;
    }
    if ((var_r1_2 & 0x40) || (var_r1_2 & 0x400)) {
        arg0->field_2b830 -= var_r0_2;
    }
    if ((var_r1_2 & 0x80) || (var_r1_2 & 2)) {
        arg0->field_2b830 += var_r0_2;
    }
    if ((var_r1_2 & 0x10) || (var_r1_2 & 1)) {
        arg0->field_2b82e += var_r0_2;
    }
    if ((var_r1_2 & 0x20) || (var_r1_2 & 0x800)) {
        arg0->field_2b82e -= var_r0_2;
    }
    if (var_r0_2 == 8) {
        arg0->field_2b82e = (arg0->field_2b82e + 4) & ~7;
        arg0->field_2b830 = (arg0->field_2b830 + 4) & ~7;
    }
    ClampS16_021eb858((s16 *) (&arg0->padding_0[0x2E] + 0x2B800), -0x1FF, (s16) (0xFFFFFE01U >> 0x17));
    ClampS16_021eb858((s16 *) (&arg0->padding_59[0x7D7] + 0x2B000), -0x1FF, (s16) (0xFFFFFE01U >> 0x17));
    SetEditorObjectPositionClamped((struct Data_func_ov019_021fb9cc_arg0 *) arg0, arg0->field_2b82e, arg0->field_2b830, 1);
    if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
        var_r0_3 = M2C_FIELD(&target_020c975c, s32 *, 0);
    } else {
        var_r0_3 = 0;
    }
    if (var_r0_3 != 0) {
        return;
    }
    if (((u32) (arg0->field_cb0 << 0x1F) >> 0x1F) != 0) {
        return;
    }
    UpdatePopupSideArrows(arg0);
}
