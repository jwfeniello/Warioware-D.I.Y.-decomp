/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartScreenFadeOnce target_02005f30
#define SetControlVisibility target_0200ea20
#define IsSceneEnabled target_02039dbc
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetFrameTileDataPtr target_021f5f54
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define UpdateWidgetMotionAnimation target_02037d88
#define SetWidgetValueAndAnimate target_02039324
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define ApplyGraphicsEditorToolMode target_021e6d18
#define ApplyGraphicsSelection target_021f1dd4
#define RenderStampListIcons target_021f20c4
#define LoadImageResourceToSprite target_021f293c
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define ResetGraphicsFrameAnim target_021f34a4
#define UpdateToggleButtonFrame1DDFC target_021f4250
#define WriteCanvasToEditTarget target_021f51f4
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

struct Data_StartScreenFadeOnce_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[1];
    u32 field_d50d4;
};
struct Data_ResetMenuSoundState_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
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
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_SelectNodeEntry_arg0 {
    u8 padding_0[214];
    s16 field_d6;
    u16 field_d8;
};
struct Data_AnimatePromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_AnimatePromptTextFromTable_arg1_field4 * field_4;
};
struct Data_UpdateWidgetMotionAnimation_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[332];
    u16 field_164;
};
struct Data_SetWidgetValueAndAnimate_arg0_field23b4 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_SetWidgetValueAndAnimate_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[5476];
    struct Data_SetWidgetValueAndAnimate_arg0_field23b4 * field_23b4;
    u8 padding_23b8[16];
    u32 field_23c8;
    u32 field_23cc;
    u32 field_23d0;
    u32 field_23d4;
    u8 padding_23d8[4];
    u32 field_23dc;
    u32 field_23e0;
    u8 field_23e4;
    u8 field_23e5;
};
struct Data_func_ov017_021e4ff0_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
    u8 field_1cd9d;
    u8 padding_1cd9e[4014];
    u32 field_1dd4c;
    u32 field_1dd50;
    u8 padding_1dd54[48];
    u32 field_1dd84;
    u8 padding_1dd88[84];
    u32 field_1dddc;
    u32 field_1dde0;
};
struct Data_func_ov017_021e6d18_arg0 {
    u8 padding_0[11362];
    s16 field_2c62;
    u8 padding_2c64[7530];
    s16 field_49ce;
    u8 padding_49d0[5158];
    s16 field_5df6;
    u8 padding_5df8[94108];
    u32 field_1cd94;
    u8 padding_1cd98[4];
    u8 field_1cd9c;
    u8 padding_1cd9d[39];
    u8 field_1cdc4;
};
struct Data_func_ov017_021e8ef4_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[1834];
    s16 field_2c62;
    u8 padding_2c64[34528];
    u8 field_b344;
    u8 padding_b345[9999];
    u8 field_da54;
    u8 padding_da55[62271];
    u32 field_1cd94;
    u8 padding_1cd98[4];
    u8 field_1cd9c;
    u8 field_1cd9d;
    u8 padding_1cd9e[38];
    u8 field_1cdc4;
    u8 padding_1cdc5[7];
    u8 field_1cdcc;
    u8 field_1cdcd;
    u8 padding_1cdce[3958];
    u32 field_1dd44;
    u32 field_1dd48;
    u32 field_1dd4c;
    u32 field_1dd50;
    u8 padding_1dd54[24];
    u32 field_1dd6c;
    u32 field_1dd70;
    u8 padding_1dd74[16];
    u32 field_1dd84;
    u32 field_1dd88;
    u8 padding_1dd8c[8];
    u32 field_1dd94;
    u8 padding_1dd98[92];
    u32 field_1ddf4;
    u32 field_1ddf8;
    u8 padding_1ddfc[8];
    u32 field_1de04;
    u8 padding_1de08[4];
    u32 field_1de0c;
    u32 field_1de10;
    u32 field_1de14;
};
struct Data_func_ov017_021e8ef4_arg1 {
    u8 padding_0[32];
    u8 field_20;
};
struct Data_func_ov017_021efc38_arg0 {
    u8 padding_0[9500];
    u32 field_251c;
    u8 padding_2520[20];
    u32 field_2534;
    u8 padding_2538[112820];
    u8 field_1ddec;
    u8 padding_1dded[3];
    u32 field_1ddf0;
    u8 padding_1ddf4[12];
    u32 field_1de00;
    u8 padding_1de04[72];
    u32 field_1de4c;
};
struct Data_func_ov017_021f1dd4_arg0 {
    u8 padding_0[23140];
    u8 field_5a64;
    u8 padding_5a65[371];
    u8 field_5bd8;
    u8 padding_5bd9[15387];
    u8 field_97f4;
    u8 padding_97f5[367];
    u8 field_9964;
    u8 padding_9965[367];
    u8 field_9ad4;
    u8 padding_9ad5[367];
    u8 field_9c44;
    u8 padding_9c45[367];
    u8 field_9db4;
    u8 padding_9db5[5519];
    u8 field_b344;
    u8 padding_b345[72271];
    u32 field_1cd94;
    u8 padding_1cd98[6];
    u8 field_1cd9e;
    u8 padding_1cd9f[12];
    u8 field_1cdab;
    u8 padding_1cdac[3988];
    u32 field_1dd40;
    u8 padding_1dd44[92];
    s32 field_1dda0;
    s32 field_1dda4;
    s32 field_1dda8;
    s32 field_1ddac;
    u8 padding_1ddb0[28];
    u32 field_1ddcc;
    u32 field_1ddd0;
};
struct Data_func_ov017_021f20c4_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[112828];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f293c_arg0 {
    u8 padding_0[9424];
    u32 field_24d0;
    u32 field_24d4;
};
struct Data_func_ov017_021f33b0_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
    u8 padding_1cd9d[8];
    u8 field_1cda5;
};
struct Data_func_ov017_021f34a4_arg0 {
    u8 padding_0[118175];
    u8 field_1cd9f;
    u8 padding_1cda0[4];
    u8 field_1cda4;
};
struct Data_func_ov017_021f4250_arg0 {
    u8 padding_0[122364];
    u8 field_1ddfc;
    u8 padding_1ddfd[3];
    u32 field_1de00;
};
struct Data_func_ov017_021f4ea4_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[11206];
    s16 field_2c62;
    u8 padding_2c64[34528];
    u8 field_b344;
    u8 padding_b345[72284];
    u8 field_1cda1;
    u8 padding_1cda2[3998];
    u32 field_1dd40;
};
struct Data_func_ov017_021f5f54_arg0 {
    u8 padding_0[9504];
    u32 field_2520;
    u8 padding_2524[108665];
    u8 field_1cd9d;
};
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_02200628;
extern M2C_UNK target_022042c4;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 target_021a2c88;
extern s32 target_022052c4;
extern s32 target_022054fc;
extern struct Data_ResetMenuSoundState_arg0 target_020ca010;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s32 IsSceneEnabled(void);
s32 FinishGraphicsToolStep_021f4ea4(struct Data_func_ov017_021f4ea4_arg0 *);
s32 GetFrameTileDataPtr(struct Data_func_ov017_021f5f54_arg0 *, s32);
void LoadTwoResources(M2C_UNK *);
void StartScreenFadeOnce(struct Data_StartScreenFadeOnce_arg0 *, s32);
void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void SelectNodeEntry(struct Data_SelectNodeEntry_arg0 *, s16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void UpdateWidgetMotionAnimation(struct Data_UpdateWidgetMotionAnimation_arg0 *, s16, s16, s16, s16, s16);
void SetWidgetValueAndAnimate(struct Data_SetWidgetValueAndAnimate_arg0 *, s32);
void ResetGraphicsCanvasForAssetType(struct Data_func_ov017_021e4ff0_arg0 *, s32, s32);
void ApplyGraphicsEditorToolMode(struct Data_func_ov017_021e6d18_arg0 *);
void target_021efc38(struct Data_func_ov017_021efc38_arg0 *, s32);
void ApplyGraphicsSelection(struct Data_func_ov017_021f1dd4_arg0 *);
void RenderStampListIcons(struct Data_func_ov017_021f20c4_arg0 *);
void LoadImageResourceToSprite(struct Data_func_ov017_021f293c_arg0 *, M2C_UNK *);
void DrawGraphicsEditorBrushPanel_021f33b0(struct Data_func_ov017_021f33b0_arg0 *);
void ResetGraphicsFrameAnim(struct Data_func_ov017_021f34a4_arg0 *);
void UpdateToggleButtonFrame1DDFC(struct Data_func_ov017_021f4250_arg0 *);
void WriteCanvasToEditTarget(void *);

void ov017_021e8ef4_usa_optimizer_match(struct Data_func_ov017_021e8ef4_arg0 *arg0, struct Data_func_ov017_021e8ef4_arg1 *arg1) {
    s16 outgoing_4;
    s32 outgoing_0;
    s16 var_r1;
    s32 var_r1_2;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    u32 temp_r0;
    u32 var_r3_2;
    u8 var_r2;

    if (arg0->field_2c62 == 6) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    arg0->field_1cd9d = var_r2;
    ApplyGraphicsSelection((struct Data_func_ov017_021f1dd4_arg0 *) arg0);
    FinishGraphicsToolStep_021f4ea4((struct Data_func_ov017_021f4ea4_arg0 *) arg0);
    arg0->field_1cd94 = 0;
    if (arg0->field_1cd9d == 0) {
        var_r6 = 1;
        arg0->field_1ddf8 = arg0->field_1ddf4;
        arg0->field_1cdcc = 1;
        if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
            var_r6 = 0;
        }
        temp_r0 = arg0->field_2534;
        if (var_r6 != 0) {
            var_r3 = 1;
        } else {
            var_r3 = 2;
        }
        arg0->field_1de04 = ((target_021a2bb4 - (((s32) (temp_r0 + (temp_r0 >> 0x1F)) >> 1) - var_r3)) * 0xE) + target_021a2b78;
    } else {
        arg0->field_1de14 = arg0->field_1de10;
        arg0->field_1cdcd = 1;
        arg0->field_1de04 = (arg0->field_1de0c * 0xB) + M2C_FIELD(arg0, s16 *, 0x1DE08);
    }
    WriteCanvasToEditTarget(arg0);
    var_r3_2 = 1;
    arg0->field_1cd9c = 1;
    arg0->field_1dd44 = 0;
    arg0->field_1dd48 = 0;
    if (arg0->field_1cd9d == 0) {
        var_r3_2 = 8;
    }
    arg0->field_1dd94 = var_r3_2;
    arg0->field_1dd88 = arg0->field_1dd84;
    arg0->field_1dd6c = arg0->field_1dd4c;
    arg0->field_1dd70 = arg0->field_1dd50;
    ResetGraphicsCanvasForAssetType((struct Data_func_ov017_021e4ff0_arg0 *) arg0, target_021a2c88, GetFrameTileDataPtr((struct Data_func_ov017_021f5f54_arg0 *) arg0, (s32) arg0->field_1de04));
    arg0->field_1ddf4 = 0;
    if (target_021a2bb4 != 0) {
        target_021a2bb4 = 0;
        target_021a2b78 = 0;
    }
    if (arg0->field_1cd9d != 0) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0xE20] + 0xA000), 0xF0);
        LoadTwoResources(&target_022052c4);
        LoadImageResourceToSprite((struct Data_func_ov017_021f293c_arg0 *) arg0, &target_022054fc);
        UpdateToggleButtonFrame1DDFC((struct Data_func_ov017_021f4250_arg0 *) arg0);
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x278] + 0xDC00), 0);
    }
    target_021efc38((struct Data_func_ov017_021efc38_arg0 *) arg0, 0x38);
    RenderStampListIcons((struct Data_func_ov017_021f20c4_arg0 *) arg0);
    target_020c0b5c = arg0->field_2c62;
    M2C_FIELD(arg0, s16 *, 0x1CD9A) = (s16) M2C_FIELD(arg0, s16 *, 0x1CD98);
    if (arg0->field_1cd9d != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SelectNodeEntry((struct Data_SelectNodeEntry_arg0 *) (&arg0->padding_0[0x38C] + 0x2800), var_r1);
    ApplyGraphicsEditorToolMode((struct Data_func_ov017_021e6d18_arg0 *) arg0);
    outgoing_0 = (s32) M2C_FIELD(&target_02200628, s16 *, 2);
    outgoing_4 = (s32) M2C_FIELD(&target_02200628, s16 *, 4);
    if (arg0->field_1cd9d != 0) {
        var_r6_2 = 2;
    } else {
        var_r6_2 = 0;
    }
    UpdateWidgetMotionAnimation((struct Data_UpdateWidgetMotionAnimation_arg0 *) (&arg0->padding_0[0x940] + 0x1C000), (s16) (M2C_FIELD(&target_022042c4, s16 *, 8) + 1 + var_r6_2), M2C_FIELD(&target_022042c4, s16 *, 2), (s16) (M2C_FIELD(&target_022042c4, s16 *, 4) + 0xC0), outgoing_0, outgoing_4);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) arg1, 0);
    arg1->field_20 |= 0x80;
    if (arg0->field_1cd9d != 0) {
        var_r3_3 = 3;
    } else {
        var_r3_3 = 1;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, var_r3_3, (s32) outgoing_0);
    SetWidgetValueAndAnimate((struct Data_SetWidgetValueAndAnimate_arg0 *) arg0, 0);
    AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, (s32) arg0->field_1cd9d, 0);
    ResetGraphicsFrameAnim((struct Data_func_ov017_021f34a4_arg0 *) arg0);
    arg0->field_b344 = (arg0->field_b344 & ~1) | 1;
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0x378] + 0x9000), 0, 0);
    arg0->field_da54 = (arg0->field_da54 & ~1) | 1;
    M2C_FIELD(arg0, s16 *, 0x1C394) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x1C396) = 0x60;
    DrawGraphicsEditorBrushPanel_021f33b0((struct Data_func_ov017_021f33b0_arg0 *) arg0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 1;
    if (IsSceneEnabled() != 0) {
        ResetMenuSoundState(&target_020ca010, 0x10);
        if (arg0->field_1cdc4 == 0) {
            StartScreenFadeOnce((struct Data_StartScreenFadeOnce_arg0 *) &target_020ca010, 0x166);
        } else {
            StartScreenFadeOnce((struct Data_StartScreenFadeOnce_arg0 *) &target_020ca010, 0x14C);
        }
    }
    var_r1_2 = 1;
    if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
        var_r1_2 = 0;
    }
    if ((var_r1_2 != 0) && (arg0->field_1cd9d == 0)) {
        var_r7 = 2;
        do {
            SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((var_r7 * 0x174) + (s32) (&arg0->padding_0[0x234] + 0x6400)), 0);
            var_r7 += 1;
        } while (var_r7 < 0xE);
    }
    M2C_FIELD(M2C_FIELD(&target_021a0a6c, void **, 4), s16 *, 0x22) = 0xFFF8;
    M2C_FIELD(M2C_FIELD(&target_021a0a6c, void **, 0x1C), s16 *, 0x22) = 0xFFF8;
}
