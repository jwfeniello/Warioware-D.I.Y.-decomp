/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationModePanel ov012_021e3f2c_usa_refined
#define SetControlVisibility target_0200ea20
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshCreationModeStatusDisplay target_021e7c8c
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov012_021e3f2c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[10513];
    s16 field_296a;
    u8 padding_296c[1536];
    u8 field_2f6c;
    u8 padding_2f6d[42931];
    u8 field_d720;
};
struct Data_func_ov012_021e787c_arg0 {
    u8 padding_0[10602];
    s16 field_296a;
};
struct Data_func_ov012_021e7c8c_arg0 {
    u8 padding_0[10602];
    s16 field_296a;
};
extern s32 target_021a2ca8;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void DrawCreationModeBackgrounds(struct Data_func_ov012_021e787c_arg0 *);
void RefreshCreationModeStatusDisplay(struct Data_func_ov012_021e7c8c_arg0 *);

void ShowCreationModePanel(volatile struct Data_func_ov012_021e3f2c_arg0 *arg0) {
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_4;
    s32 var_r1_5;
    s32 var_r1_6;

    arg0->field_58 &= ~0x80;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x54] + 0x1E800), 0);
    DrawCreationModeBackgrounds((struct Data_func_ov012_021e787c_arg0 *) arg0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x3B] + 0x2800), 1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x123] + 0x9800), 1);
    if (target_021a2ca8 != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_d720 = (arg0->field_d720 & ~1) | (var_r1 & 1);
    if (arg0->field_296a == 0) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x4B] + 0x9800), var_r1_2);
    if (arg0->field_296a == 1) {
        var_r1_3 = 1;
    } else {
        var_r1_3 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x1AB] + 0x10800), var_r1_3);
    if (arg0->field_296a == 2) {
        var_r1_4 = 1;
    } else {
        var_r1_4 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x43] + 0x17800), var_r1_4);
    if (arg0->field_296a == 2) {
        var_r1_5 = 1;
    } else {
        var_r1_5 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x35B] + 0x1D800), var_r1_5);
    if (arg0->field_296a == 3) {
        var_r1_6 = 1;
    } else {
        var_r1_6 = 0;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x16B] + 0x17C00), var_r1_6);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x2F3] + 0x2C00), 1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x293] + 0x18000), 0);
    arg0->field_2f6c &= ~0x80;
    RefreshCreationModeStatusDisplay((struct Data_func_ov012_021e7c8c_arg0 *) arg0);
}

