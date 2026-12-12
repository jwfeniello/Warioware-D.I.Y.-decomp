/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGraphicsEditorModeSubPanel ov017_021ecbbc_usa_m2c_records_sweep_sp2p4_natural
#define SelectAnimationFrameButton ov017_021ed4e0_usa_m2c_records_sweep_sp2p4_natural
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RefreshGraphicsEditorState target_021eca68
#define BuildRotatedStampImage target_021f0180
#define UpdateToggleButtonFrame1DDFC target_021f4250
#define UpdateToggleButtonFrame1DE2C target_021f429c
#define UpdateToggleButtonFrame1DE18 target_021f42e8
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

struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_SetPromptTextImmediate_arg0 {
    u8 padding_0[9168];
    u32 field_23d0;
    u32 field_23d4;
};
struct Data_func_ov017_021eca68_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
    u8 padding_1cda7[40];
    u8 field_1cdcf;
};
struct Data_func_ov017_021ecbbc_arg0 {
    u8 padding_0[11362];
    s16 field_2c62;
};
struct Data_func_ov017_021ed4e0_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov017_021ed4e0_arg0 {
    u8 padding_0[122428];
    u8 field_1de3c;
};
struct Data_func_ov017_021efc38_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[112916];
    u32 field_1de4c;
};
struct Data_func_ov017_021f0180_arg0 {
    u8 padding_0[18894];
    s16 field_49ce;
    u8 padding_49d0[103484];
    u32 field_1de0c;
};
struct Data_func_ov017_021f0d50_arg0 {
    u8 padding_0[20986];
    s16 field_51fa;
    u8 padding_51fc[101432];
    u32 field_1de34;
    u32 field_1de38;
    u8 padding_1de3c[12];
    u32 field_1de48;
    u32 field_1de4c;
};
struct Data_func_ov017_021f4250_arg0 {
    u8 padding_0[122364];
    u8 field_1ddfc;
    u8 padding_1ddfd[3];
    u32 field_1de00;
};
struct Data_func_ov017_021f429c_arg0 {
    u8 padding_0[122412];
    u8 field_1de2c;
    u8 padding_1de2d[3];
    u32 field_1de30;
};
struct Data_func_ov017_021f42e8_arg0 {
    u8 padding_0[122392];
    u8 field_1de18;
    u8 padding_1de19[3];
    u32 field_1de1c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a2760;
s8 * GetMessageString(M2C_UNK *, s32);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
void SetPromptTextImmediate(struct Data_SetPromptTextImmediate_arg0 *, s32);
void RefreshGraphicsEditorState(struct Data_func_ov017_021eca68_arg0 *);
void target_021efc38(struct Data_func_ov017_021efc38_arg0 *, s32);
void BuildRotatedStampImage(struct Data_func_ov017_021f0180_arg0 *, s32);
void target_021f0d50(struct Data_func_ov017_021f0d50_arg0 *, s32);
void UpdateToggleButtonFrame1DDFC(struct Data_func_ov017_021f4250_arg0 *);
void UpdateToggleButtonFrame1DE2C(struct Data_func_ov017_021f429c_arg0 *);
void UpdateToggleButtonFrame1DE18(struct Data_func_ov017_021f42e8_arg0 *);

void OpenGraphicsEditorModeSubPanel(struct Data_func_ov017_021ecbbc_arg0 *arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s8 var_r0;
    s8 var_r0_2;
    s8 var_r0_3;

    temp_r0 = arg0->field_2c62;
    switch (temp_r0) {
    case 6:
        SetPromptTextImmediate((struct Data_SetPromptTextImmediate_arg0 *) arg0, (s32) GetMessageString(&target_021a2760, 0xF000E));
        break;
    case 7:
        SetPromptTextImmediate((struct Data_SetPromptTextImmediate_arg0 *) arg0, (s32) GetMessageString(&target_021a2760, 0xF000F));
        break;
    default:
        SetPromptTextImmediate((struct Data_SetPromptTextImmediate_arg0 *) arg0, (s32) GetMessageString(&target_021a2760, 0xF000D));
        break;
    }
    temp_r0_2 = arg0->field_2c62;
    switch (temp_r0_2) {
    case 6:
        if (M2C_FIELD(arg0, s32 *, 0x1CDB4) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, s8 *, 0x1DE18) = var_r0;
        M2C_FIELD(arg0, s32 *, 0x1DE1C) = (s32) M2C_FIELD(arg0, s32 *, 0x1CDB8);
        UpdateToggleButtonFrame1DE18((struct Data_func_ov017_021f42e8_arg0 *) arg0);
        BuildRotatedStampImage((struct Data_func_ov017_021f0180_arg0 *) arg0, 0x38);
        break;
    case 7:
        if (M2C_FIELD(arg0, s32 *, 0x1CDB4) != 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        M2C_FIELD(arg0, s8 *, 0x1DE2C) = var_r0_2;
        M2C_FIELD(arg0, s32 *, 0x1DE30) = (s32) M2C_FIELD(arg0, s32 *, 0x1CDB8);
        UpdateToggleButtonFrame1DE2C((struct Data_func_ov017_021f429c_arg0 *) arg0);
        target_021f0d50((struct Data_func_ov017_021f0d50_arg0 *) arg0, 0x38);
        break;
    default:
        if (M2C_FIELD(arg0, s32 *, 0x1CDB4) != 0) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        M2C_FIELD(arg0, s8 *, 0x1DDFC) = var_r0_3;
        M2C_FIELD(arg0, s32 *, 0x1DE00) = (s32) M2C_FIELD(arg0, s32 *, 0x1CDB8);
        UpdateToggleButtonFrame1DDFC((struct Data_func_ov017_021f4250_arg0 *) arg0);
        target_021efc38((struct Data_func_ov017_021efc38_arg0 *) arg0, 0x38);
        break;
    }
    RefreshGraphicsEditorState((struct Data_func_ov017_021eca68_arg0 *) arg0);
}

void SelectAnimationFrameButton(struct Data_func_ov017_021ed4e0_arg0 *arg0, struct Data_func_ov017_021ed4e0_arg1 *arg1) {
    u8 outgoing_0;

    if (arg0->field_1de3c == (arg1->field_bc + 1)) {
        return;
    }
    PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 4), s16 *, 0x14));
    arg0->field_1de3c = arg1->field_bc + 1;
    target_021f0d50((struct Data_func_ov017_021f0d50_arg0 *) arg0, 0x38);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *) (&arg0->padding_0[0x3F8] + 0x12C00), M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, outgoing_0);
}

