/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScenePaletteButton ov016_021e37c4_usa_pointees
#define SetControlVisibility target_0200ea20
#define GetPaletteWidgetState target_021e3890
#define SeekControlAnimationToEnd target_0200e360
#define MoveSpriteToObjectPos target_0200f144
#define ActivateButtonAndPlaySound target_02037bd4_a3731669319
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

struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov016_021e37c4_arg0 {
    u8 padding_0[50900];
    u32 field_c6d4;
};
struct Data_func_ov016_021e3890_arg0 {
    u8 padding_0[50888];
    u32 field_c6c8;
    u8 padding_c6cc[4];
    u32 field_c6d0;
    u32 field_c6d4;
};
extern s32 target_021a2c90;
s32 GetPaletteWidgetState(struct Data_func_ov016_021e3890_arg0 *);
u32 SeekControlAnimationToEnd(struct Data_SeekControlAnimationToEnd_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void target_02037bd4(void *, void *, u8, s32, s32);

void UpdateScenePaletteButton(struct Data_func_ov016_021e37c4_arg0 *arg0, s32 arg1) {
    extern void ActivateButtonAndPlaySound(void *, void *, s32, s32, s32);
    s32 outgoing_0;
    s32 temp_r3;
    s32 var_r4;

    arg0->field_c6d4 = (u32) arg1;
    if ((arg1 >= 0) && (arg1 < 9)) {
        if (((u32) (arg0->padding_0[0x4FA0] << 0x1C) >> 0x1F) != 0) {
            var_r4 = 1;
        } else {
            var_r4 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0xF80] + 0x4000), 1);
        MoveSpriteToObjectPos(&arg0->padding_0[0xF80] + 0x4000, (void *) ((arg0->field_c6d4 * 0x170) + (s32) (((u8 *)(arg0) + 0x4400))), 8U, 4);
        if (var_r4 == 0) {
            SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->padding_0[0xF80] + 0x4000));
        }
        temp_r3 = GetPaletteWidgetState((struct Data_func_ov016_021e3890_arg0 *) arg0);
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, &arg0->padding_0[0x1D8] + 0x6000, target_021a2c90, temp_r3, outgoing_0);
        return;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0xF80] + 0x4000), 0);
}

