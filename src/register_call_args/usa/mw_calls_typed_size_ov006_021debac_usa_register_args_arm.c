/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitProfileSelectionSceneDisplay ov006_021debac_usa_register_args
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define AttachSpriteWidgetToVector target_020114b0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define ShowRecordScenePrompt_021e209c target_021e209c
#define ConfigureMenuDisplayMode target_021e20bc
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define StartAnimationAndSetFrame_021e136c target_021e136c
#define GetRuleFrameEntry target_021e1a2c
#define PickRandomSceneVariant_021e20ac target_021e20ac
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define StartScreenFadeOnce target_02005f30
#define AllocateTileBuffer target_02008d08
#define FillTilemapRange target_02008e20
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define SetSpriteAnimParams target_020118bc
#define InitMicSampler target_02018318
#define InitializeScenePromptControls target_02035678
#define InitSceneFadeAnimation target_02039948
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define ReleaseSceneResources_021df3d4 target_021df3d4
#define GetArrayElement16 target_02088374
#define GetMessageString target_0200c3cc
#define UpdateMenuTextScroll target_020437b0
#define RequestSceneMode target_02002298
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SaveWidgetPositionAndReset target_0200ee98
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define UpdateMicPitchLevel target_02018410
#define CommitSaveWithWorkerSync target_0202c25c
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSelectionPromptLayout target_02038880
#define WriteEditedText_0203b55c target_0203b55c
#define DrawThreeSpriteLabels target_021e1110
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

struct Data_RequestSceneMode_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_DestructSceneBase_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u32 field_a4;
    u32 field_a8;
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
    u32 field_bc;
    u32 field_c0;
    u32 field_c4;
    u32 field_c8;
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u32 field_f4;
    u8 field_f8;
    u8 padding_f9[3];
    u32 field_fc;
    u8 field_100;
    u8 padding_101[3];
    u32 field_104;
    u8 field_108;
    u8 padding_109[3];
    u32 field_10c;
    u8 field_110;
    u8 padding_111[3];
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u32 field_120;
    u32 field_124;
    u32 field_128;
    u32 field_12c;
    u32 field_130;
    u32 field_134;
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u32 field_144;
    u32 field_148;
    u32 field_14c;
    u32 field_150;
    u32 field_154;
    u32 field_158;
    u32 field_15c;
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u32 field_190;
    u32 field_194;
    u32 field_198;
    u32 field_19c;
    u32 field_1a0;
    u32 field_1a4;
    u32 field_1a8;
    u32 field_1ac;
    u32 field_1b0;
    u32 field_1b4;
    u32 field_1b8;
    u32 field_1bc;
    u32 field_1c0;
    u32 field_1c4;
    u32 field_1c8;
    u32 field_1cc;
    u32 field_1d0;
    u8 padding_1d4[8];
    u32 field_1dc;
    u32 field_1e0;
    u32 field_1e4;
    u32 field_1e8;
    u32 field_1ec;
    u32 field_1f0;
    u32 field_1f4;
    u32 field_1f8;
    u32 field_1fc;
    u32 field_200;
    u32 field_204;
    u32 field_208;
    u32 field_20c;
    u32 field_210;
    u32 field_214;
    u32 field_218;
    u32 field_21c;
    u8 field_220;
    u8 padding_221[3];
    u32 field_224;
    u8 field_228;
    u8 padding_229[3];
    u32 field_22c;
    u8 field_230;
    u8 padding_231[3];
    u32 field_234;
    u8 field_238;
    u8 padding_239[3];
    u32 field_23c;
    u32 field_240;
    u32 field_244;
    u32 field_248;
    u32 field_24c;
    u32 field_250;
    u32 field_254;
    u8 field_258;
    u8 field_259;
    u8 padding_25a[2];
    u32 field_25c;
    u32 field_260;
    u32 field_264;
};
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[120];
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
struct Data_SaveWidgetPositionAndReset_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_AttachChildToVector_02010eb0_arg0 {
    u8 padding_0[204];
    u32 field_cc;
    u32 field_d0;
};
struct Data_SetSpriteAnimParams_arg0 {
    u8 padding_0[224];
    u32 field_e0;
    u32 field_e4;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_UpdateMicPitchLevel_arg0 {
    u8 padding_0[4144];
    u32 field_1030;
    u8 field_1034;
};
struct Data_InitializeScenePromptControls_arg0 {
    u8 padding_0[272];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[157];
    u8 field_1bd;
    u8 padding_1be[54];
    u32 field_1f4;
    u8 padding_1f8[124];
    u32 field_274;
    u8 padding_278[352];
    u16 field_3d8;
    u8 padding_3da[10];
    u32 field_3e4;
    u8 padding_3e8[352];
    u16 field_548;
    u8 padding_54a[10];
    u32 field_554;
    u8 padding_558[352];
    u16 field_6b8;
    u8 padding_6ba[10];
    u32 field_6c4;
    u8 padding_6c8[352];
    u16 field_828;
    u8 padding_82a[10];
    u32 field_834;
    u8 padding_838[364];
    u32 field_9a4;
    u8 padding_9a8[352];
    u16 field_b08;
    u8 padding_b0a[10];
    u32 field_b14;
    u8 padding_b18[352];
    u16 field_c78;
    u8 padding_c7a[42];
    u8 field_ca4;
    u8 padding_ca5[59];
    u32 field_ce0;
    u32 field_ce4;
};
struct Data_ConfigurePromptWindow_020386ec_arg0 {
    u8 padding_0[324];
    u32 field_144;
    u16 field_148;
    u8 padding_14a[6];
    u32 field_150;
    u8 padding_154[4];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[24];
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
};
struct Data_SetSelectionPromptLayout_arg0 {
    u8 padding_0[304];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u8 padding_150[64];
    u32 field_190;
    u16 field_194;
    u16 field_196;
    u8 field_198;
};
struct Data_InitializeNameKeyboardLayout_arg0 {
    u8 padding_0[216];
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u8 padding_e8[46060];
    u32 field_b4d4;
    u8 padding_b4d8[332];
    u8 field_b624;
    u8 field_b625;
};
struct Data_WriteEditedText_0203b55c_arg0 {
    u8 padding_0[46630];
    u8 field_b626;
};
struct Data_UpdateMenuTextScroll_arg0 {
    u8 padding_0[204];
    u8 field_cc;
    u8 field_cd;
};
struct Data_SetBackgroundControlValue_arg0 {
    u8 padding_0[80];
    u32 field_50;
    u8 padding_54[104];
    u32 field_bc;
    u8 padding_c0[12];
    u8 field_cc;
};
struct Data_GetArrayElement16_arg0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_Class_CFactory {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u32 field_24d0;
    u32 field_24d4;
    u8 padding_24d8[168];
    u32 field_2580;
    u8 padding_2584[2788];
    u32 field_3068;
    u8 padding_306c[3740];
    u32 field_3f08;
    u8 padding_3f0c[2136];
    u32 field_4764;
    u32 field_4768;
    u8 padding_476c[1096];
    u32 field_4bb4;
    u32 field_4bb8;
    u8 padding_4bbc[340];
    u32 field_4d10;
    u8 padding_4d14[2008];
    u32 field_54ec;
    u32 field_54f0;
    u8 padding_54f4[50928];
    u32 field_11be4;
    u8 padding_11be8[4];
    u32 field_11bec;
    u32 field_11bf0;
};
struct Data_func_ov006_021dfe78_arg0 {
    u8 padding_0[21740];
    u32 field_54ec;
    u32 field_54f0;
    u8 padding_54f4[50924];
    u8 field_11be0;
    u8 padding_11be1[7];
    u32 field_11be8;
};
struct Data_func_ov006_021e02d8_arg0 {
    u8 padding_0[21740];
    u32 field_54ec;
    u32 field_54f0;
};
struct Data_func_ov006_021e0334_arg0 {
    u8 padding_0[72676];
    u32 field_11be4;
};
struct Data_func_ov006_021e06c4_arg0 {
    u8 padding_0[17272];
    u16 field_4378;
    u16 field_437a;
    u8 padding_437c[328];
    u16 field_44c4;
    u8 padding_44c6[200];
    u8 field_458e;
};
struct Data_func_ov006_021e0894_arg1 {
    u8 padding_0[32];
    u8 field_20;
};
struct Data_func_ov006_021e0940_arg0 {
    u8 padding_0[17236];
    s16 field_4354;
    u8 padding_4356[366];
    s16 field_44c4;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e17a0;
extern s32 target_020ca010;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 StartAnimationAndSetFrame_021e136c;
extern s32 target_021e13ac;
extern s32 target_021e146c;
extern s32 GetRuleFrameEntry;
extern s32 target_021e1aec;
extern s32 target_021e1da4;
extern s32 target_021e1ea4;
extern s32 target_021e2064;
extern s32 target_021e2074;
extern s32 target_021e2080;
extern s32 target_021e208c;
extern s32 ShowRecordScenePrompt_021e209c;
extern s32 PickRandomSceneVariant_021e20ac;
extern s32 ConfigureMenuDisplayMode;
extern s32 target_021e20cc;
extern s32 target_021e20d8;
extern s32 target_021e20e4;
extern s32 target_021e20f0;
extern s32 target_021e2104;
extern s32 target_021e2118;
extern struct Data_DestructSceneBase_arg0 target_020c94f4;
extern struct Data_FillTilemapRange_arg0 target_021a0b48;
extern u8 target_021a2d4c;
extern u8 target_021a2d5f;
s32 LoadCanvasCharFileWithFormat(void *, M2C_UNK *, s32, s32);
s32 CheckFileExistsWhenIdle(void *, s32);
s32 GetArrayElement16(struct Data_GetArrayElement16_arg0 *, u32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 * LoadAndRegisterPaletteFile(void *, M2C_UNK *, s32);
u32 * LoadAndRegisterTextureFile(void *, M2C_UNK *, s32);
u8 UpdateMenuTextScroll(struct Data_UpdateMenuTextScroll_arg0 *);
void LoadTwoResources(M2C_UNK *);
void RequestSceneMode(struct Data_RequestSceneMode_arg0 *, s32);
void DestructSceneBase(struct Data_DestructSceneBase_arg0 *);
void ApplyDisplaySettings(void *);
void PlaySoundEffect(void *, s32);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void AllocateTileBuffer(void *, u32);
void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void ResetBackgroundLayers(M2C_UNK *);
void ReloadBackgroundPalettes(M2C_UNK *);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void LoadSceneCharResource(s32, M2C_UNK *, s32, s32);
void LoadMessageBank(M2C_UNK *, s32);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SaveWidgetPositionAndReset(struct Data_SaveWidgetPositionAndReset_arg0 *);
void RestartControlAnimation(void *, u16);
void AttachChildToVector_02010eb0(struct Data_AttachChildToVector_02010eb0_arg0 *, void *);
void AttachSpriteWidgetToVector(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void SetSpriteAnimParams(struct Data_SetSpriteAnimParams_arg0 *, s32, s32, s32);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
void InitMicSampler(void *);
void UpdateMicPitchLevel(struct Data_UpdateMicPitchLevel_arg0 *);
void CommitSaveWithWorkerSync(M2C_UNK *);
void InitializeScenePromptControls(struct Data_InitializeScenePromptControls_arg0 *);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ConfigurePromptWindow_020386ec(struct Data_ConfigurePromptWindow_020386ec_arg0 *, void *, s32, s32);
void SetSelectionPromptLayout(struct Data_SetSelectionPromptLayout_arg0 *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
void InitSceneFadeAnimation(void *);
void InitializeNameKeyboardLayout(struct Data_InitializeNameKeyboardLayout_arg0 *, s32, s32, s32, s32);
void WriteEditedText_0203b55c(struct Data_WriteEditedText_0203b55c_arg0 *, u8 *, s32);
void OpenTextEditorField(void *, s32);
void CallLoadCanvasTextScreen(void *);
void SetBackgroundControlValue(struct Data_SetBackgroundControlValue_arg0 *, s32);
void ReleaseSceneResources_021df3d4(struct Data_Class_CFactory *);
void DrawThreeSpriteLabels(void *, M2C_UNK *);

void InitProfileSelectionSceneDisplay(struct Data_Class_CFactory *arg0) {
    s32 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    void *outgoing_0;
    s32 var_r2_5;
    struct Data_Class_CFactory *var_r0;
    struct Data_Class_CFactory *var_r0_2;
    struct Data_Class_CFactory *var_r0_3;
    struct Data_Class_CFactory *var_r0_4;
    struct Data_Class_CFactory *var_r0_5;
    struct Data_Class_CFactory *var_r1;
    struct Data_Class_CFactory *var_r1_2;
    struct Data_Class_CFactory *var_r1_3;
    struct Data_Class_CFactory *var_r1_4;
    struct Data_Class_CFactory *var_r2;
    struct Data_Class_CFactory *var_r2_2;
    struct Data_Class_CFactory *var_r2_3;
    struct Data_Class_CFactory *var_r2_4;
    struct Data_Class_CFactory *var_r2_6;
    struct Data_Class_CFactory *var_r3;
    struct Data_Class_CFactory *var_r3_2;
    struct Data_Class_CFactory *var_r3_3;
    u32 *temp_r0;

    ReleaseSceneResources_021df3d4(arg0);
    InitializeScenePromptControls((struct Data_InitializeScenePromptControls_arg0 *) arg0);
    LoadMessageBank(&target_021a2760, 0x18);
    DestructSceneBase(&target_020c94f4);
    target_020c94f4.field_130 = 1;
    target_020c94f4.field_138 = 0x15;
    target_020c94f4.field_194 = 0;
    target_020c94f4.field_190 = 1;
    target_020c94f4.field_198 = 2;
    target_020c94f4.field_18c = 3;
    target_020c94f4.field_13c = 0;
    target_020c94f4.field_14c = 1;
    target_020c94f4.field_15c = 0;
    target_020c94f4.field_178 = 1;
    target_020c94f4.field_148 = 1;
    target_020c94f4.field_158 = 5;
    target_020c94f4.field_170 = 3;
    target_020c94f4.field_188 = 7;
    target_020c94f4.field_4 = 0;
    target_020c94f4.field_10 = 0x13;
    target_020c94f4.field_68 = 0;
    target_020c94f4.field_70 = 1;
    target_020c94f4.field_6c = 2;
    target_020c94f4.field_64 = 3;
    target_020c94f4.field_14 = 0;
    target_020c94f4.field_24 = 0;
    target_020c94f4.field_34 = 0;
    target_020c94f4.field_4c = 0;
    target_020c94f4.field_20 = 1;
    target_020c94f4.field_30 = 6;
    target_020c94f4.field_48 = 3;
    target_020c94f4.field_60 = 1;
    ApplyDisplaySettings(&target_020c94f4);
    LoadTwoResources(&target_021e2064);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_021e2074, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x38, &target_021e2080, 0);
    LoadCharacterGraphicsFile(0x14, &target_021e208c, 0, 1);
    LoadCharacterGraphicsFile(0x15, &target_021e208c, 0, 1);
    LoadCharacterGraphicsFile(0x16, &target_021e208c, 0, 1);
    LoadCharacterGraphicsFile(0x24, &ShowRecordScenePrompt_021e209c, 0, 1);
    LoadCharacterGraphicsFile(0x25, &ShowRecordScenePrompt_021e209c, 0, 1);
    LoadSceneCharResource(0x30, &PickRandomSceneVariant_021e20ac, 0, 1);
    ResetBackgroundLayers(&target_021a0ad0);
    AllocateTileBuffer(&target_021a0b34, 3U);
    ReloadBackgroundPalettes(&target_021a0ad0);
    M2C_FIELD(&target_021a0ad0, s8 *, 0x60) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x74) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x88) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x10) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x24) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x38) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x4C) = 1;
    LoadScreenTilemap(&target_021a0b20, &ConfigureMenuDisplayMode, 0, 0);
    LoadScreenTilemap(&target_021a0ad0, &ConfigureMenuDisplayMode, 0, 0);
    arg0->field_24c8 = (u32) LoadAndRegisterPaletteFile(&arg0->padding_3c[0x494] + 0x2000, &target_021e20cc, 0);
    arg0->field_24cc = (u32) LoadAndRegisterTextureFile(&arg0->padding_3c[0x98] + 0x2400, &target_021e20d8, 0);
    LoadTwoResources(&target_021e20e4);
    LoadCanvasCharFileWithFormat(&arg0->padding_3c[0x9C] + 0x2400, &target_021e20f0, 0, 0);
    LoadScreenTilemap(((void *)arg0) + 0x2500, &target_021e2104, 0, 0);
    LoadScreenTilemap(&arg0->padding_3c[0xD8] + 0x2400, &target_021e2118, 0, 0);
    var_r0 = arg0;
    if (arg0 != NULL) {
        var_r0 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r0;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_3c[0x7C] + 0x4C00, &arg0->padding_3c[0xD54] + 0x4000, &target_021e13ac, 3, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r2 = arg0;
    if (arg0 != NULL) {
        var_r2 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    arg0->field_4d10 = (u32) var_r2;
    InitSceneFadeAnimation(&arg0->padding_3c[0xD54] + 0x4000);
    var_r0_2 = arg0;
    if (arg0 != NULL) {
        var_r0_2 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r0_2;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_4[0xC] + 0x3000, &arg0->padding_3c[0xAC] + 0x3000, &target_021e146c, 6, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r1 = arg0;
    if (arg0 != NULL) {
        var_r1 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    arg0->field_3068 = (u32) var_r1;
    var_r2_2 = arg0;
    if (arg0 != NULL) {
        var_r2_2 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r2_2;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_3c[0xE74] + 0x3000, &arg0->padding_3c[0x34C] + 0x3C00, &StartAnimationAndSetFrame_021e136c, 1, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r1_2 = arg0;
    if (arg0 != NULL) {
        var_r1_2 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    var_r2_3 = arg0;
    arg0->field_3f08 = (u32) var_r1_2;
    if (arg0 != NULL) {
        var_r2_3 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r2_3;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_3c[0xEC] + 0x2400, ((void *)arg0) + 0x2600, &target_021e1ea4, 7, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r2_4 = arg0;
    if (arg0 != NULL) {
        var_r2_4 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    arg0->field_2580 = (u32) var_r2_4;
    if (M2C_FIELD(&target_021a4d24, u8 *, 0xC31) == 0) {
        SetControlVisibility(((void *)arg0) + 0x2600, 0);
        arg0->field_11be4 = 1;
    }
    if (M2C_FIELD(&target_021a2d24, u8 *, 0x6B6) == 0) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_3c[0x734] + 0x2000), 0);
        if (arg0->field_11be4 == 1) {
            arg0->field_11be4 = 2;
        }
    }
    if (M2C_FIELD(&target_021a4d24, u8 *, 0xB24) == 0) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_3c[0xCF4] + 0x2000), 0);
    }
    var_r0_3 = arg0;
    if (arg0 != NULL) {
        var_r0_3 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r0_3;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_3c[0x14C] + 0x3800, &arg0->padding_3c[0xA24] + 0x3000, &GetRuleFrameEntry, 3, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r1_3 = arg0;
    if (arg0 != NULL) {
        var_r1_3 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    M2C_FIELD(arg0, struct Data_Class_CFactory **, 0x39E0) = var_r1_3;
    var_r1_4 = arg0;
    if (arg0->padding_54f4[0xC6EC] != 0) {
        var_r2_5 = 1;
    } else {
        var_r2_5 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x11BE8) = var_r2_5;
    if (arg0 != NULL) {
        var_r1_4 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r1_4;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_3c[0xBC] + 0x4000, &arg0->padding_3c[0x194] + 0x4000, &target_021e1aec, 3, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r3 = arg0;
    if (arg0 != NULL) {
        var_r3 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    M2C_FIELD(arg0, struct Data_Class_CFactory **, 0x4150) = var_r3;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_3c[0xBC] + 0x4000), 0);
    var_r0_4 = arg0;
    if (arg0 != NULL) {
        var_r0_4 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    outgoing_0 = var_r0_4;
    outgoing_4 = arg0->field_24d0;
    outgoing_8 = arg0->field_24d4;
    outgoing_c = 0;
    AttachSpriteWidgetToVector(&arg0->padding_3c[0x5E4] + 0x4000, &arg0->padding_3c[0x2BC] + 0x4400, &target_021e1da4, 4, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    var_r3_2 = arg0;
    if (arg0 != NULL) {
        var_r3_2 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    M2C_FIELD(arg0, struct Data_Class_CFactory **, 0x4678) = var_r3_2;
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0xEC] + 0x2400);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_4[0xC] + 0x3000);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x14C] + 0x3800);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0xE74] + 0x3000);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x5E4] + 0x4000);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x7C] + 0x4C00);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x1A4] + 0x5000);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x48] + 0xC00);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0xD8] + 0x5400);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x26C] + 0x5000);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0x160]);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->field_38, &arg0->padding_3c[0xBC] + 0x4000);
    temp_r0 = &arg0->field_38;
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) temp_r0, ((void *)temp_r0) + 0x5400);
    var_r2_6 = arg0;
    if (arg0 != NULL) {
        var_r2_6 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    M2C_FIELD(arg0, struct Data_Class_CFactory **, 0x556C) = var_r2_6;
    outgoing_0 = 0x34;
    InitializeNameKeyboardLayout((struct Data_InitializeNameKeyboardLayout_arg0 *) (&arg0->padding_3c[0xD8] + 0x5400), 0x370, 9, 0x68, (s32) outgoing_0);
    arg0->padding_54f4[0xB646] = 0;
    OpenTextEditorField(&arg0->padding_3c[0xD8] + 0x5400, 1);
    M2C_FIELD(arg0, s16 *, 0x10B3E) = 2;
    SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_3c[0x340] + 0x10000), 2);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_3c[0xD8] + 0x5400), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_3c[0x48] + 0xC00), 0);
    SetSpriteAnimParams((struct Data_SetSpriteAnimParams_arg0 *) (&arg0->padding_3c[0x26C] + 0x5000), (s32) arg0->field_24d0, (s32) arg0->field_24d4, 0);
    M2C_FIELD(arg0, s16 *, 0x52BC) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x52BE) = 0x74;
    var_r3_3 = arg0;
    if (arg0 != NULL) {
        var_r3_3 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    M2C_FIELD(arg0, struct Data_Class_CFactory **, 0x5300) = var_r3_3;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_3c[0x26C] + 0x5000), 0);
    var_r0_5 = arg0;
    if (arg0 != NULL) {
        var_r0_5 = (struct Data_Class_CFactory *) &arg0->field_38;
    }
    M2C_FIELD(arg0, struct Data_Class_CFactory **, 0x5490) = var_r0_5;
    arg0->padding_4d14[0x745] = (arg0->padding_4d14[0x745] & ~1) | 1;
    InitMicSampler(&arg0->padding_3c[0x34C] + 0x10800);
    CallLoadCanvasTextScreen(&arg0->padding_3c[0x3AC] + 0x2000);
    SetBackgroundControlValue((struct Data_SetBackgroundControlValue_arg0 *) (&arg0->padding_3c[0x3AC] + 0x2000), 0x18);
    FillTilemapRange(&target_021a0b48, 0U);
    CheckFileExistsWhenIdle(&target_020ca010, 0x13);
    StartScreenFadeOnce(&target_020ca010, 0x160);
}
