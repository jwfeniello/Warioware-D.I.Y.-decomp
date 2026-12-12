/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneSelectionScreen ov016_021e2f24_usa_value_layout
#define SeekControlAnimationToEnd target_0200e360
#define ConfigureSceneDisplayControls target_021e296c
#define InitializeSceneSelectionWidgets target_021e2abc
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define RefreshScenePaletteWidgets target_021e3684
#define UpdateScenePaletteButton target_021e37c4
#define OpenTextPreviewEditor target_021e3dec
#define ConfigureSceneDisplayWindow target_021e4064
#define UpdateStorageNotificationState target_021e419c
#define GetSpriteShapeSizeIndex target_02007eb0
#define DynamicCast target_020b6384
#define GetPaletteWidgetState target_021e3890
#define GetMessageString target_0200c3cc
#define GetPaletteWidgetState_021e38b8 target_021e38b8
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define ReloadBackgroundPalettes target_02009b8c
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define AnimateSceneDisplayWidget target_021e2a0c
#define StartWidgetPulseAnimation target_021e2cb0
#define AnimateSceneWidgetExit target_021e2d30
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define OpenRecordSelectionScreen target_021e2ffc
#define OpenScenePaletteScreen target_021e3470
#define ShowRecordScenePrompt_021e390c target_021e390c
#define DrawSelectedEntryMessage target_021e3aa0
#define DrawWrappedMessage target_021e3bec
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK UpdateStorageNotificationState;
extern M2C_UNK target_021e41a0;
extern M2C_UNK target_021e41ec;
extern M2C_UNK target_021e421c;
extern M2C_UNK target_021e53f0;
extern s32 target_020c0544;
extern s32 target_020c0570;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s32 target_021e6108;
s32 GetSpriteShapeSizeIndex(s32);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 GetPaletteWidgetState(void *);
s8 * GetMessageString(M2C_UNK *, s32);
u16 GetPaletteWidgetState_021e38b8(void *);
u32 SeekControlAnimationToEnd(void *);
void LoadTwoResources(M2C_UNK *);
void ResetMenuSoundState(void *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void ReloadBackgroundPalettes(M2C_UNK *);
void CloseControlIfOpen(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void SetWidgetListVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void DrawPromptText(M2C_UNK *, void *, s8 *);
void ClearTopScreenTilemap(void *);
void ConfigureSceneDisplayControls(void *);
void AnimateSceneDisplayWidget(void *, void *);
void InitializeSceneSelectionWidgets(s32);
void StartWidgetPulseAnimation(void *);
void AnimateSceneWidgetExit(void *, void *);
void SetSceneControlsVisibility_021e2e78(void *);
void OpenRecordSelectionScreen(void *);
void UpdateSceneSelectionPalette(void *, s32);
void UpdateSceneSelectionWidget(void *, s32);
void OpenScenePaletteScreen(void *);
void RefreshScenePaletteWidgets(void *, s32);
void UpdateScenePaletteButton(void *, s32);
void ShowRecordScenePrompt_021e390c(void *);
void DrawSelectedEntryMessage(void *, s32);
void DrawWrappedMessage(void *, s8 *);
void OpenTextPreviewEditor(void *);
void ConfigureSceneDisplayWindow(void *, u32);

void InitSceneSelectionScreen(void *arg0, u8 arg1) {
    s32 var_r7;

    switch (target_021a2ca0) {
    case 0:
        if (arg1 != 0) {
            ConfigureSceneDisplayControls(arg0);
            return;
        }
        int v=4;M2C_FIELD(arg0, s32 *, 0xC6C0) = v;
        ConfigureSceneDisplayWindow(arg0, M2C_FIELD(arg0, s32 *, 0xC6C0));
        UpdateSceneSelectionPalette(arg0, M2C_FIELD(arg0, s32 *, 0xC6C8));
        UpdateSceneSelectionWidget(arg0, M2C_FIELD(arg0, s32 *, 0xC6CC));
        RefreshScenePaletteWidgets(arg0, M2C_FIELD(arg0, s32 *, 0xC6D0));
        UpdateScenePaletteButton(arg0, M2C_FIELD(arg0, s32 *, 0xC6D4));
        OpenTextPreviewEditor(arg0);
        var_r7 = 0;
        do {
            SeekControlAnimationToEnd((void *) ((var_r7 * 0x170) + (s32) (arg0 + 0x56F0)));
            var_r7 += 1;
        } while (var_r7 < 3);
        SeekControlAnimationToEnd(arg0 + 0xC84);
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0xC6C0) = 5;
        InitializeSceneSelectionWidgets((s32) arg0);
        return;
    }
}
