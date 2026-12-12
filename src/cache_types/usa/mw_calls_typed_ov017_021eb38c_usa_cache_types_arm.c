/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleFrameOverlayButton ov017_021eb38c_usa_cache_types
#define AnimatePromptTextFromTable target_02037cf8
#define GetObjectAnimationByte16 target_02031458
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define ToggleBackgroundLayerButton target_021eb2c0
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

struct Data_AnimatePromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_AnimatePromptTextFromTable_arg1_field4 * field_4;
};
struct Data_func_ov017_021eb2c0_arg0 {
    u8 padding_0[118185];
    u8 field_1cda9;
    u8 field_1cdaa;
};
struct Data_func_ov017_021eb38c_arg0 {
    u8 padding_0[118185];
    u8 field_1cda9;
    u8 field_1cdaa;
};
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;
s32 GetObjectAnimationByte16(s32, s32, s32);
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, int, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void ToggleBackgroundLayerButton(struct Data_func_ov017_021eb2c0_arg0 *, void *);

void ToggleFrameOverlayButton(struct Data_func_ov017_021eb38c_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    s32 var_r1;
    s32 var_r2;

    if (GetObjectAnimationByte16(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) == 1) {
        PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, 3);
        AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, 2, 0);
        return;
    }
    if ((arg0->field_1cda9 != 0) && (arg0->field_1cdaa == 0)) {
        ToggleBackgroundLayerButton((struct Data_func_ov017_021eb2c0_arg0 *) arg0, &arg0->padding_0[0xC60] + 0xC000);
    }
    if (arg0->field_1cdaa == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_1cdaa = var_r1;
    if (!(var_r1 & 0xFF)) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    outgoing_0 = 0;
    u32 call_value_26_0 = (u32)(arg0);
    ActivateButtonAndPlaySound(arg0, arg1, var_r2, 1, outgoing_0);
    AnimatePromptTextFromTable(call_value_26_0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, (s32) arg0->field_1cdaa, 0);
}
