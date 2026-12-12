/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleBackgroundLayerButton ov017_021eb2c0_usa_recovered_types
#define DrawSelectionFrame target_021f2d0c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ToggleFrameOverlayButton target_021eb38c
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define DrawEditorBackgroundTiles target_021f2b74
#define UpdateGraphicsMenuObjects target_021f3ae8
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

struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov017_021eb2c0_arg0 {
    u8 padding_0[118185];
    u8 field_1cda9;
};
struct Data_func_ov017_021f180c_arg0 {
    u8 padding_0[122188];
    u32 field_1dd4c;
    u32 field_1dd50;
    u32 field_1dd54;
    u32 field_1dd58;
    u32 field_1dd5c;
    u32 field_1dd60;
    u32 field_1dd64;
    u32 field_1dd68;
    u8 padding_1dd6c[44];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    u32 field_1dddc;
    u32 field_1dde0;
};
struct Data_func_ov017_021f2b74_arg0 {
    u8 padding_0[121028];
    u32 field_1d8c4;
};
struct Data_func_ov017_021f2d0c_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
};
struct Data_func_ov017_021f311c_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
};
struct Data_func_ov017_021f3ae8_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
};
u32 DrawSelectionFrame(struct Data_func_ov017_021f2d0c_arg0 *);
void ActivateButtonAndPlaySound(void *, void *, s32, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void ToggleFrameOverlayButton(void *, void *);
void ClampCanvasScrollAndUpdateArrows(struct Data_func_ov017_021f180c_arg0 *);
void DrawEditorBackgroundTiles(struct Data_func_ov017_021f2b74_arg0 *);
void target_021f311c(struct Data_func_ov017_021f311c_arg0 *);
void UpdateGraphicsMenuObjects(struct Data_func_ov017_021f3ae8_arg0 *, s32);

void ToggleBackgroundLayerButton(struct Data_func_ov017_021eb2c0_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    s32 var_r1;
    s32 var_r2;

    if ((arg0->field_1cda9 == 0) && (M2C_FIELD(arg0, u8 *, 0x1CDAA) != 0)) {
        ToggleFrameOverlayButton(arg0, &arg0->padding_0[0xDD0] + 0xC000);
    }
    if (arg0->field_1cda9 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_1cda9 = var_r1;
    if (var_r1 & 0xFF) {
        DrawEditorBackgroundTiles((struct Data_func_ov017_021f2b74_arg0 *) arg0);
    }
    if (arg0->field_1cda9 == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    outgoing_0 = 0;
    u32 call_value_24_3 = (u32)(0);
    ActivateButtonAndPlaySound(arg0, arg1, var_r2, 1, outgoing_0);
    AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, (s32) arg0->field_1cda9, call_value_24_3);
    ClampCanvasScrollAndUpdateArrows((struct Data_func_ov017_021f180c_arg0 *) arg0);
    DrawSelectionFrame((struct Data_func_ov017_021f2d0c_arg0 *) arg0);
    target_021f311c((struct Data_func_ov017_021f311c_arg0 *) arg0);
    UpdateGraphicsMenuObjects((struct Data_func_ov017_021f3ae8_arg0 *) arg0, 0);
}
