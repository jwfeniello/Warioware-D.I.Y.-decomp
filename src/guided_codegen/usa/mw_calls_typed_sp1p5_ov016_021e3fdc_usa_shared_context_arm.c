/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneDisplayWindow ov016_021e3fdc_usa_shared_context
#define AnimateSceneDisplayWidget target_021e2a0c
#define ConfigureSceneDisplayWindow target_021e4064
#define LoadTwoResources target_0200136c
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define ReloadBackgroundPalettes target_02009b8c
#define SeekControlAnimationToEnd target_0200e360
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePosition target_0200efac
#define MoveSpriteToObjectPos target_0200f144
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define HideTransferPromptControls target_020387d4
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define InitializeSelectedSceneRecord target_021e0694
#define ConfigureSceneDisplayControls target_021e296c
#define InitializeSceneSelectionWidgets target_021e2abc
#define StartWidgetPulseAnimation target_021e2cb0
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define RefreshScenePaletteWidgets target_021e3684
#define UpdateScenePaletteButton target_021e37c4
#define DrawSelectedEntryMessage target_021e3aa0
#define DrawWrappedMessage target_021e3bec
#define OpenTextPreviewEditor target_021e3dec
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetPaletteWidgetState target_021e3890
#define GetMessageString target_0200c3cc
#define GetPaletteWidgetState_021e38b8 target_021e38b8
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
LoadTwoResources();
PlaySoundEffect();
ResetMenuSoundState();
LoadTileResourceAt();
LoadScreenTilemap();
FillTilemapSequence();
ReloadBackgroundPalettes();
SeekControlAnimationToEnd();
CloseControlIfOpen();
SetControlVisibility();
SetAnimationActive();
MoveWidgetToAbsolutePosition();
MoveSpriteToObjectPos();
RestartControlAnimation();
SetWidgetListVisibility();
SetEntryAnimation();
ShowControlWithParams();
ActivateButtonAndPlaySound();
HideTransferPromptControls();
DrawPromptText();
ClearTopScreenTilemap();
InitializeSelectedSceneRecord();
ConfigureSceneDisplayControls();
AnimateSceneDisplayWidget();
InitializeSceneSelectionWidgets();
StartWidgetPulseAnimation();
SetSceneControlsVisibility_021e2e78();
UpdateSceneSelectionPalette();
UpdateSceneSelectionWidget();
RefreshScenePaletteWidgets();
UpdateScenePaletteButton();
DrawSelectedEntryMessage();
DrawWrappedMessage();
OpenTextPreviewEditor();
ConfigureSceneDisplayWindow();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021e41a0;
extern M2C_UNK target_021e41ec;
extern M2C_UNK target_021e421c;
extern M2C_UNK target_021e53f0;
extern M2C_UNK target_021e6108;
extern s32 target_021a2c24;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
s32 GetSpriteShapeSizeIndex();
s32 GetPaletteWidgetState();
s8 *GetMessageString();
u16 GetPaletteWidgetState_021e38b8();

void UpdateSceneDisplayWindow(void *arg0) {
  M2C_UNK *context = &target_020c94f4;

  if (M2C_FIELD(arg0, s32 *, 0xC6E8) == 0x1000) {
    AnimateSceneDisplayWidget(arg0, arg0 + 0x5B40, 1);
  } else {
    M2C_FIELD(&(*context), s32 *, 0x138) =
        (s32)((M2C_FIELD(&(*context), s32 *, 0x138) | 1) & ~8);
  }
  ConfigureSceneDisplayWindow(arg0, M2C_FIELD(arg0, s32 *, 0xC6C4));
}
