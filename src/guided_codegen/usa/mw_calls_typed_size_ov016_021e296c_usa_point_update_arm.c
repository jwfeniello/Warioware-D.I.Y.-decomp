/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneDisplayControls ov016_021e296c_usa_point_update
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define ConfigureSceneDisplayWindow target_021e4064
#define UpdateStorageNotificationState target_021e419c
#define GetSpriteShapeSizeIndex target_02007eb0
#define DynamicCast target_020b6384
#define GetPaletteWidgetState target_021e3890
#define GetMessageString target_0200c3cc
#define GetPaletteWidgetState_021e38b8 target_021e38b8
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define ReloadBackgroundPalettes target_02009b8c
#define StartWidgetMotionDefault target_0200d75c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define AnimateSceneDisplayWidget target_021e2a0c
#define InitializeSceneSelectionWidgets target_021e2abc
#define StartWidgetPulseAnimation target_021e2cb0
#define AnimateSceneWidgetExit target_021e2d30
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define OpenRecordSelectionScreen target_021e2ffc
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define OpenScenePaletteScreen target_021e3470
#define RefreshScenePaletteWidgets target_021e3684
#define UpdateScenePaletteButton target_021e37c4
#define ShowRecordScenePrompt_021e390c target_021e390c
#define DrawSelectedEntryMessage target_021e3aa0
#define OpenTextPreviewEditor target_021e3dec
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

struct Data_FillTilemapSequence_arg0 {
    u8 padding_0[14];
    u16 field_e;
};
struct Data_PushAnimationKeyframe_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[12];
    u32 field_24;
};
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_CloseControlIfOpen_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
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
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_ov016_021e1f44_arg0 {
    u8 padding_0[50912];
    u32 field_c6e0;
};
struct Data_func_ov016_021e1fcc_arg1 {
    u8 padding_0[180];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov016_021e1fcc_arg0 {
    u8 padding_0[29404];
    u32 field_72dc;
    u32 field_72e0;
};
struct Data_func_ov016_021e2018_arg0 {
    u8 padding_0[50908];
    u8 field_c6dc;
};
struct Data_func_ov016_021e2094_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov016_021e2094_arg0 {
    u8 padding_0[36396];
    u32 field_8e2c;
    u32 field_8e30;
    u8 padding_8e34[56];
    u32 field_8e6c;
};
struct Data_func_ov016_021e2140_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov016_021e2140_arg0 {
    u8 padding_0[36180];
    u32 field_8d54;
    u32 field_8d58;
};
struct Data_func_ov016_021e2268_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov016_021e2344_arg0 {
    u8 padding_0[50056];
    u32 field_c388;
    u32 field_c38c;
};
struct Data_func_ov016_021e2688_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov016_021e296c_arg0 {
    u8 padding_0[23756];
    u32 field_5ccc;
    u32 field_5cd0;
    u8 padding_5cd4[56];
    u32 field_5d0c;
    u8 padding_5d10[364];
    u32 field_5e7c;
    u8 padding_5e80[364];
    u32 field_5fec;
};
struct Data_func_ov016_021e2ffc_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e3268_arg0 {
    u8 padding_0[50888];
    u32 field_c6c8;
};
struct Data_func_ov016_021e3358_arg0 {
    u8 padding_0[50892];
    u32 field_c6cc;
};
struct Data_func_ov016_021e3470_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e3684_arg0 {
    u8 padding_0[50896];
    u32 field_c6d0;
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
struct Data_func_ov016_021e38b8_arg0 {
    u8 padding_0[50888];
    u32 field_c6c8;
    u8 padding_c6cc[4];
    u32 field_c6d0;
};
struct Data_func_ov016_021e390c_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e3aa0_arg0 {
    u8 padding_0[50904];
    u32 field_c6d8;
};
struct Data_func_ov016_021e3dec_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[47627];
    u32 field_c6bc;
    u8 padding_c6c0[46692];
    u32 field_17d24;
    u32 field_17d28;
    u32 field_17d2c;
    u32 field_17d30;
    u32 field_17d34;
    u32 field_17d38;
};
struct Data_func_ov016_021e3fdc_arg0 {
    u8 padding_0[50920];
    u32 field_c6e8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK UpdateStorageNotificationState;
extern M2C_UNK target_021e41a0;
extern M2C_UNK target_021e41ec;
extern M2C_UNK target_021e421c;
extern M2C_UNK target_021e53f0;
extern s32 target_020c0544;
extern s32 target_020c0570;
extern s32 target_020c0588;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s32 target_021e6108;
extern struct Data_FillTilemapSequence_arg0 target_021a0b0c;
s32 GetSpriteShapeSizeIndex(s32);
s32 DynamicCast(u32 *, M2C_UNK *, M2C_UNK *, s32);
s32 GetPaletteWidgetState(struct Data_func_ov016_021e3890_arg0 *);
s8 * GetMessageString(M2C_UNK *, s32);
u16 GetPaletteWidgetState_021e38b8(struct Data_func_ov016_021e38b8_arg0 *);
u32 SeekControlAnimationToEnd(struct Data_SeekControlAnimationToEnd_arg0 *);
void LoadTwoResources(M2C_UNK *);
void ResetMenuSoundState(void *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTilemapSequence(struct Data_FillTilemapSequence_arg0 *, u32, s32, u16, u32, u32);
void ReloadBackgroundPalettes(M2C_UNK *);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void PushAnimationKeyframe(struct Data_PushAnimationKeyframe_arg0 *, u16, s16, s16, s16, u8, u8, s16);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void CloseControlIfOpen(struct Data_CloseControlIfOpen_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void SetWidgetListVisibility(void *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void DrawPromptText(M2C_UNK *, void *, s8 *);
void ClearTopScreenTilemap(void *);
void target_021e296c(struct Data_func_ov016_021e296c_arg0 *);
void AnimateSceneDisplayWidget(void *, void *);
void InitializeSceneSelectionWidgets(s32);
void StartWidgetPulseAnimation(void *);
void AnimateSceneWidgetExit(void *, void *);
void SetSceneControlsVisibility_021e2e78(void *);
void OpenRecordSelectionScreen(struct Data_func_ov016_021e2ffc_arg0 *);
void UpdateSceneSelectionPalette(struct Data_func_ov016_021e3268_arg0 *, s32);
void UpdateSceneSelectionWidget(struct Data_func_ov016_021e3358_arg0 *, s32);
void OpenScenePaletteScreen(struct Data_func_ov016_021e3470_arg0 *);
void RefreshScenePaletteWidgets(struct Data_func_ov016_021e3684_arg0 *, s32);
void UpdateScenePaletteButton(struct Data_func_ov016_021e37c4_arg0 *, s32);
void ShowRecordScenePrompt_021e390c(struct Data_func_ov016_021e390c_arg0 *);
void DrawSelectedEntryMessage(struct Data_func_ov016_021e3aa0_arg0 *, s32);
void OpenTextPreviewEditor(struct Data_func_ov016_021e3dec_arg0 *);
void ConfigureSceneDisplayWindow(void *, u32);

void ConfigureSceneDisplayControls(struct Data_func_ov016_021e296c_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    u32 temp_r1;

    VOL_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) ((VOL_FIELD(&target_020c94f4, s32 *, 0x138) & ~1) | 8);
    ConfigureSceneDisplayWindow(arg0, 0U);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x1B40] + 0x4000), 1);
    SetWidgetListVisibility(&arg0->padding_0[0x1B40] + 0x4000, 0);
    arg0->field_5d0c = 0;
    arg0->field_5e7c = 0;
    arg0->field_5fec = 0;
    RestartControlAnimation(&arg0->padding_0[0x18] + 0x5C00, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e53f0, u32 *, 0x168);
        point.y = VOL_FIELD(&target_021e53f0, s32 *, 0x16C) - 0x70;
        *(struct Point *)&(arg0->field_5ccc) = point;
    }
}
