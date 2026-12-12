/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorPlaybackSpeedWidget ov019_021e9a38_usa_pointees
#define SetEntryAnimation target_02011960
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

struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov019_021e9a38_arg0 {
    u8 padding_0[24804];
    u16 field_60e4;
    u8 padding_60e6[36];
    u16 field_610a;
    u8 padding_610c[153148];
    u32 field_2b748;
};
extern M2C_UNK target_0220cd30;
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void SetEditorPlaybackSpeedWidget(struct Data_func_ov019_021e9a38_arg0 *arg0, s32 arg1) {
    int var_r2;
    s16 var_r2_2;

    arg0->field_60e4 = ((arg0->field_2b748 - 1) * 0x19) + M2C_FIELD(&target_0220cd30, s16 *, 0xC2);
    if (arg0->field_2b748 == 1) {
        var_r2 = -2;
    } else {
        var_r2 = 0;
    }
    var_r2_2 = var_r2;
    if (arg1 != 0) {
        var_r2_2 += 1;
    }
    arg0->field_610a = (u16) var_r2_2;
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0xD0] + 0x6000), 0, (s32) arg0->field_2b748);
}

