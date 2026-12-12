/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ZoomOutGraphicsCanvas ov017_021e877c_usa_recovered_operand
#define GetBrushSizeIndex target_021f5e64
#define PlaySoundEffect target_02005ba4
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define AnimatePromptTextFromTable target_02037cf8
#define DynamicCast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define ClampInt_021e4664 target_021e4664
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define SetZoomLevelIcon target_021f3518
#define CountUtf8Characters target_02001174
#define IsSceneEnabled target_02039dbc
#define _s32_div_f target_020b3f68
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetFrameTileDataPtr target_021f5f54
#define GetMessageString target_0200c3cc
#define DrawSelectionFrame target_021f2d0c
#define LoadTwoResources target_0200136c
#define ApplySpriteOnce target_02005bbc
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define ResetAllNodeEntries target_02011d3c
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateWidgetMotionAnimation target_02037d88
#define SetWidgetValueAndAnimate target_02039324
#define AnimatePromptText target_0203956c
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define ApplyGraphicsEditorToolMode target_021e6d18
#define WrapValueToRange target_021e98b0
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define ApplyGraphicsSelection target_021f1dd4
#define RenderStampListIcons target_021f20c4
#define LoadStampSheetAndRenderIcons target_021f2358
#define RenderTextStampGlyphs target_021f266c
#define LoadImageResourceToSprite target_021f293c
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

struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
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
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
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
struct Data_ResetAllNodeEntries_arg0 {
    u8 padding_0[204];
    u32 field_cc;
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
struct Data_AnimatePromptText_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[140];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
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
struct Data_func_ov017_021e8598_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
    u8 padding_1cda7[39];
    u8 field_1cdce;
    u8 padding_1cdcf[4021];
    s32 field_1dd84;
    u8 padding_1dd88[8];
    s32 field_1dd90;
    u32 field_1dd94;
    u32 field_1dd98;
    u32 field_1dd9c;
};
struct Data_func_ov017_021e877c_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
    u8 padding_1cda7[39];
    u8 field_1cdce;
    u8 padding_1cdcf[4021];
    s32 field_1dd84;
    u8 padding_1dd88[8];
    u32 field_1dd90;
    s32 field_1dd94;
    u32 field_1dd98;
    u32 field_1dd9c;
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
struct Data_func_ov017_021e935c_arg0 {
    u8 padding_0[118183];
    u8 field_1cda7;
};
struct Data_func_ov017_021e94ac_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[36];
    u32 field_255c;
    u8 padding_2560[1794];
    s16 field_2c62;
    u8 padding_2c64[7530];
    s16 field_49ce;
    u8 padding_49d0[2090];
    s16 field_51fa;
    u8 padding_51fc[17544];
    u8 field_9684;
    u8 padding_9685[79639];
    u8 field_1cd9c;
    u8 padding_1cd9d[4183];
    u32 field_1ddf4;
    u8 padding_1ddf8[20];
    u32 field_1de0c;
    u32 field_1de10;
    u8 padding_1de14[16];
    u32 field_1de24;
    u32 field_1de28;
};
struct Data_func_ov017_021ea090_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
};
struct Data_func_ov017_021ea1c4_arg0 {
    u8 padding_0[118176];
    u8 field_1cda0;
    u8 padding_1cda1[4023];
    u32 field_1dd58;
    u8 padding_1dd5c[4];
    u32 field_1dd60;
    u8 padding_1dd64[20];
    u32 field_1dd78;
    u8 padding_1dd7c[28];
    u32 field_1dd98;
    u8 padding_1dd9c[68];
    u32 field_1dde0;
};
struct Data_func_ov017_021ea1c4_arg1 {
    u8 padding_0[33];
    u8 field_21;
};
struct Data_func_ov017_021ea2a8_arg0 {
    u8 padding_0[118176];
    u8 field_1cda0;
    u8 padding_1cda1[4023];
    u32 field_1dd58;
    u8 padding_1dd5c[4];
    u32 field_1dd60;
    u8 padding_1dd64[20];
    u32 field_1dd78;
    u8 padding_1dd7c[28];
    u32 field_1dd98;
    u8 padding_1dd9c[68];
    u32 field_1dde0;
};
struct Data_func_ov017_021ea2a8_arg1 {
    u8 padding_0[33];
    u8 field_21;
};
struct Data_func_ov017_021ea388_arg0 {
    u8 padding_0[118176];
    u8 field_1cda0;
    u8 padding_1cda1[4019];
    u32 field_1dd54;
    u8 padding_1dd58[4];
    u32 field_1dd5c;
    u8 padding_1dd60[20];
    u32 field_1dd74;
    u8 padding_1dd78[32];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    u32 field_1dddc;
};
struct Data_func_ov017_021ea388_arg1 {
    u8 padding_0[33];
    u8 field_21;
};
struct Data_func_ov017_021ea46c_arg0 {
    u8 padding_0[118176];
    u8 field_1cda0;
    u8 padding_1cda1[4019];
    u32 field_1dd54;
    u8 padding_1dd58[4];
    u32 field_1dd5c;
    u8 padding_1dd60[20];
    u32 field_1dd74;
    u8 padding_1dd78[32];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    u32 field_1dddc;
};
struct Data_func_ov017_021ea46c_arg1 {
    u8 padding_0[33];
    u8 field_21;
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
    u8 padding_1dd6c[8];
    u32 field_1dd74;
    u32 field_1dd78;
    u8 padding_1dd7c[28];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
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
struct Data_func_ov017_021f2358_arg0 {
    u8 padding_0[9504];
    u32 field_2520;
    u8 padding_2524[56];
    u32 field_255c;
    u8 padding_2560[9326];
    s16 field_49ce;
    u8 padding_49d0[24788];
    u8 field_aaa4;
    u8 padding_aaa5[367];
    u8 field_ac14;
    u8 padding_ac15[78331];
    u32 field_1de10;
};
struct Data_func_ov017_021f266c_arg0_field250c_field8 {
    u8 field_0;
    u8 field_1;
};
struct Data_func_ov017_021f266c_arg0_field250c {
    u8 padding_0[8];
    struct Data_func_ov017_021f266c_arg0_field250c_field8 * field_8;
};
struct Data_func_ov017_021f266c_arg0 {
    u8 padding_0[9484];
    struct Data_func_ov017_021f266c_arg0_field250c * field_250c;
    u32 field_2510;
    u8 padding_2514[11494];
    s16 field_51fa;
    u8 padding_51fc[101420];
    s32 field_1de28;
};
struct Data_func_ov017_021f293c_arg0 {
    u8 padding_0[9424];
    u32 field_24d0;
    u32 field_24d4;
};
struct Data_func_ov017_021f2d0c_arg0 {
    u8 padding_0[46984];
    u8 field_b788;
    u8 padding_b789[367];
    u8 field_b8f8;
    u8 padding_b8f9[367];
    u8 field_ba68;
    u8 padding_ba69[367];
    u8 field_bbd8;
    u8 padding_bbd9[70083];
    u8 field_1cd9c;
    u8 padding_1cd9d[4007];
    s32 field_1dd44;
    s32 field_1dd48;
    u8 padding_1dd4c[16];
    u32 field_1dd5c;
    u32 field_1dd60;
    u8 padding_1dd64[52];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
};
struct Data_func_ov017_021f311c_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
    u8 field_1cd9d;
    u8 padding_1cd9e[9];
    u8 field_1cda7;
    u8 padding_1cda8[1];
    u8 field_1cda9;
    u8 padding_1cdaa[4010];
    s32 field_1dd54;
    s32 field_1dd58;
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
struct Data_func_ov017_021f3518_arg0 {
    u8 padding_0[122244];
    s32 field_1dd84;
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
struct Data_func_ov017_021f5e64_arg0 {
    u8 padding_0[122244];
    s32 field_1dd84;
};
struct Data_func_ov017_021f5f54_arg0 {
    u8 padding_0[9504];
    u32 field_2520;
    u8 padding_2524[108665];
    u8 field_1cd9d;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021ff8da;
extern M2C_UNK target_021ff8e4;
extern M2C_UNK target_02200628;
extern M2C_UNK target_022042c4;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern s32 target_021a2c88;
extern s32 target_022052c4;
extern s32 target_022054fc;
extern struct Data_ResetMenuSoundState_arg0 target_020ca010;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s32 CountUtf8Characters(u8 *);
s32 IsSceneEnabled(void);
s32 _s32_div_f(s32, s32);
s32 DynamicCast(u32 *, M2C_UNK *, M2C_UNK *, s32);
s32 FinishGraphicsToolStep_021f4ea4(struct Data_func_ov017_021f4ea4_arg0 *);
s32 GetBrushSizeIndex(struct Data_func_ov017_021f5e64_arg0 *);
s32 GetFrameTileDataPtr(struct Data_func_ov017_021f5f54_arg0 *, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 DrawSelectionFrame(struct Data_func_ov017_021f2d0c_arg0 *);
void LoadTwoResources(M2C_UNK *);
void PlaySoundEffect(void *, s32);
void ApplySpriteOnce(struct Data_ApplySpriteOnce_arg0 *, s32);
void StartScreenFadeOnce(struct Data_StartScreenFadeOnce_arg0 *, s32);
void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer();
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void SelectNodeEntry(struct Data_SelectNodeEntry_arg0 *, s16);
void ResetAllNodeEntries(struct Data_ResetAllNodeEntries_arg0 *);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void UpdateWidgetMotionAnimation(struct Data_UpdateWidgetMotionAnimation_arg0 *, s16, s16, s16, s16, s16);
void SetWidgetValueAndAnimate(struct Data_SetWidgetValueAndAnimate_arg0 *, s32);
void AnimatePromptText(struct Data_AnimatePromptText_arg0 *, s32, s32);
void ClampInt_021e4664(s32 *, s32, s32);
void ResetGraphicsCanvasForAssetType(struct Data_func_ov017_021e4ff0_arg0 *, s32, s32);
void ApplyGraphicsEditorToolMode(struct Data_func_ov017_021e6d18_arg0 *);
void WrapValueToRange(s32 *, s32, s32);
void target_021efc38(struct Data_func_ov017_021efc38_arg0 *, s32);
void ClampCanvasScrollAndUpdateArrows(struct Data_func_ov017_021f180c_arg0 *);
void ApplyGraphicsSelection(struct Data_func_ov017_021f1dd4_arg0 *);
void RenderStampListIcons(struct Data_func_ov017_021f20c4_arg0 *);
void LoadStampSheetAndRenderIcons(struct Data_func_ov017_021f2358_arg0 *);
void RenderTextStampGlyphs(struct Data_func_ov017_021f266c_arg0 *);
void LoadImageResourceToSprite(struct Data_func_ov017_021f293c_arg0 *, M2C_UNK *);
void target_021f311c(struct Data_func_ov017_021f311c_arg0 *);
void DrawGraphicsEditorBrushPanel_021f33b0(struct Data_func_ov017_021f33b0_arg0 *);
void ResetGraphicsFrameAnim(struct Data_func_ov017_021f34a4_arg0 *);
void SetZoomLevelIcon(struct Data_func_ov017_021f3518_arg0 *);
void UpdateToggleButtonFrame1DDFC(struct Data_func_ov017_021f4250_arg0 *);
void WriteCanvasToEditTarget(void *);

void ZoomOutGraphicsCanvas(struct Data_func_ov017_021e877c_arg0 *arg0, void *arg1) {
    s32 temp_r0;
    s32 temp_r2;
    s32 temp_r3;
    struct Data_UpdateAnimationTimer_arg0 *temp_r0_2;
    void *var_r4;

    if (arg0->field_1dd84 == arg0->field_1dd90) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x550] + 0xB000), 0xCD);
    }
    if ((s32) arg0->field_1dd84 <= (s32) arg0->field_1dd94) {
        AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, 0, 0);
        PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, 3);
        return;
    }
    var_r4 = arg1;
    arg0->field_1cdce = 1;
    if (arg1 != NULL) {
        var_r4 = (void *) DynamicCast((u32 *) arg1, &target_020c0544, &target_020c0588, -1);
    }
    if (arg0->field_1dd98 == (arg0->field_1dd84 << 0xC)) {
        arg0->field_1cda6 = arg0->field_1cda5;
        arg0->field_1cda5 = 0;
        DrawGraphicsEditorBrushPanel_021f33b0((struct Data_func_ov017_021f33b0_arg0 *) arg0);
    }
    arg0->field_1dd98 = arg0->field_1dd84 << 0xC;
    temp_r0 = arg0->field_1dd84;
    temp_r3 = (s32) (temp_r0 + ((u32) temp_r0 >> 0x1F)) >> 1;
    temp_r2 = (0 - temp_r3) << 0xC;
    arg0->field_1dd84 = temp_r3;
    arg0->field_1dd9c = (u32) ((s32) (temp_r2 + ((u32) (temp_r2 >> 2) >> 0x1D)) >> 3);
    temp_r0_2 = var_r4 + 0x24;
    if ((s32) arg0->field_1dd84 > (s32) arg0->field_1dd94) {
        UpdateAnimationTimer(temp_r0_2, ((unsigned char *)arg0 + 0x1d000));
        StartAnimationSimple(var_r4 + 0x24, 0, 0xD0);
    } else {
        UpdateAnimationTimer(temp_r0_2, ((unsigned char *)arg0 + 0x1d000));
        StartAnimationSimple(var_r4 + 0x24, 0, 0xD2);
    }
    ClampInt_021e4664((s32 *) (&arg0->padding_0[0x184] + 0x1DC00), arg0->field_1dd94, (s32) arg0->field_1dd90);
    SetZoomLevelIcon((struct Data_func_ov017_021f3518_arg0 *) arg0);
    AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, GetBrushSizeIndex((struct Data_func_ov017_021f5e64_arg0 *) arg0) + 1, 0);
    PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, (s32) *(s16 *)((u8 *)&target_021ff8da + (GetBrushSizeIndex((struct Data_func_ov017_021f5e64_arg0 *) arg0) * 2)));
}
