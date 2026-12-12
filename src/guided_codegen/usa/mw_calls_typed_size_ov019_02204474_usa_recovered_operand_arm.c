/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginEditorPanelCloseTransition ov019_02204474_usa_recovered_operand
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define GetEditorToolbarOffset target_02203634
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define HideEditorPanelWithMotion target_02039864
#define SetEditorInputMode2 target_02204418
#define AnimateEditorPanel target_0220484c
#define TransitionEditorMode target_02204984
#define AnimateEditorControl target_02204bf0
#define PositionEditorPanel_0220421c target_0220421c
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

struct Data_StopSoundHandle_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_SetAnimationCallback_arg0 {
    u8 padding_0[172];
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_HideEditorPanelWithMotion_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[120];
    u32 field_ec8;
    u32 field_ecc;
};
struct Data_func_ov019_021f1b0c_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u8 padding_2580[62122];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[56];
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u8 padding_2b7ec[7];
    u8 field_2b7f3;
    u8 padding_2b7f4[100];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021f33e4_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u8 padding_2580[62122];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[292];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021fbc8c_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[60775];
    u8 field_11cac;
    u8 padding_11cad[47];
    u32 field_11cdc;
    u32 field_11ce0;
    u8 padding_11ce4[2356];
    u8 field_12618;
    u8 padding_12619[379];
    u8 field_12794;
    u8 padding_12795[3591];
    u32 field_1359c;
    u32 field_135a0;
    u32 field_135a4;
    u32 field_135a8;
    u8 padding_135ac[16];
    u32 field_135bc;
    u32 field_135c0;
    u32 field_135c4;
    u32 field_135c8;
    u8 padding_135cc[2160];
    u32 field_13e3c;
    u32 field_13e40;
    u32 field_13e44;
    u32 field_13e48;
    u8 padding_13e4c[16];
    u32 field_13e5c;
    u32 field_13e60;
    u32 field_13e64;
    u32 field_13e68;
    u8 padding_13e6c[96748];
    u32 field_2b858;
    u8 padding_2b85c[4];
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
    u8 padding_2b86c[4];
    u32 field_2b870;
};
struct Data_func_ov019_02203634_arg0 {
    u8 padding_0[178260];
    u8 field_2b854;
};
struct Data_func_ov019_0220421c_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
struct Data_func_ov019_02204474_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[143119];
    u8 field_22f68;
    u8 padding_22f69[34759];
    s32 field_2b730;
};
struct Data_func_ov019_0220484c_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[11];
    s16 field_ec38;
    s16 field_ec3a;
    u8 padding_ec3c[120];
    u32 field_ecb4;
    u32 field_ecb8;
    u8 padding_ecbc[117656];
    u8 field_2b854;
    u8 padding_2b855[3];
    u32 field_2b858;
};
struct Data_func_ov019_02204984_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
};
struct Data_func_ov019_02204bf0_arg0 {
    u8 padding_0[60676];
    u8 field_ed04;
    u8 padding_ed05[47];
    u32 field_ed34;
    u32 field_ed38;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0220b5e0;
s16 GetEditorToolbarOffset();
s32 target_021f1b0c();
void PlaySoundEffect();
void StopSoundHandle_02005be0();
void SetControlVisibility();
void SetAnimationActive();
void SetAnimationCallback();
void MoveWidgetToAbsolutePositionAlt();
void HideEditorPanelWithMotion();
void target_021f33e4();
void target_021fbc8c();
void PositionEditorPanel_0220421c();
void SetEditorInputMode2();
void AnimateEditorPanel();
void TransitionEditorMode();
void AnimateEditorControl();

void BeginEditorPanelCloseTransition(struct Data_func_ov019_02204474_arg0 *arg0) {
    u8 outgoing_0;
    s16 temp_r2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r4;

    temp_r0 = arg0->field_2b730;
    var_r4 = 1;
    if (temp_r0 == 0) {
        var_r4 = 0;
    }
    if (temp_r0 == 1) {
        var_r4 = 0;
    }
    if (temp_r0 == 2) {
        var_r4 = 0;
    }
    arg0->field_58 |= 0x80;
    SetEditorInputMode2(arg0);
    temp_r0_2 = arg0->field_2b730;
    switch (temp_r0_2) {
    case 0x2e: case 0x15:
    case 0x17:
        
    case 0x42:
    case 0x35:
    case 0x30:
    case 0x23:
    case 0xA:
        temp_r2 = GetEditorToolbarOffset((struct Data_func_ov019_02203634_arg0 *) arg0);
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *) (&arg0->padding_59[0x877] + 0xD000), 0x100, (s32) temp_r2, 8U, outgoing_0);
        SetAnimationCallback((struct Data_SetAnimationCallback_arg0 *) (&arg0->padding_59[0x877] + 0xD000), 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        break;
    }
    if (var_r4 != 0) {
        TransitionEditorMode((struct Data_func_ov019_02204984_arg0 *) arg0);
    } else {
        AnimateEditorPanel((struct Data_func_ov019_0220484c_arg0 *) arg0);
    }
    AnimateEditorControl((struct Data_func_ov019_02204bf0_arg0 *) arg0);
    target_021fbc8c((struct Data_func_ov019_021fbc8c_arg0 *) arg0, 1, var_r4);
    HideEditorPanelWithMotion((struct Data_HideEditorPanelWithMotion_arg0 *) arg0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2B] + 0xC00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x26F] + 0x2800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x38] + 0x2C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x14F] + 0x2C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2F] + 0x3000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x19F] + 0x3000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x30F] + 0x3000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x7F] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x1EF] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2DF] + 0x4000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x1BF] + 0x4400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x32F] + 0x4400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x9F] + 0x4800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x20F] + 0x4800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x11F] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x23F] + 0x3800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x35F] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x23F] + 0x3800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x35F] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2AF] + 0x5000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x1F] + 0x5400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x37F] + 0x4800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0xEF] + 0x4C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x25F] + 0x4C00), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x28] + 0x5000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x13F] + 0x5000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x36F] + 0x7800), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x19F] + 0xA800), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x787] + 0x14000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x21F] + 0x21400), 0);
    arg0->field_22f68 &= ~1;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x2767] + 0x14000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0xF] + 0x17800), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x3F7] + 0x1C000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x407] + 0x1D000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x17] + 0x18000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0xBF] + 0x1B400), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x18F] + 0x1EC00), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x34E7] + 0x1C000), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x32F] + 0x1F400), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0xEF] + 0x20800), 0);
    PlaySoundEffect(&arg0->padding_59[0x17F] + 0x2800, 0xDF);
    StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *) (&arg0->padding_59[0x987] + 0x2000), 0);
}
