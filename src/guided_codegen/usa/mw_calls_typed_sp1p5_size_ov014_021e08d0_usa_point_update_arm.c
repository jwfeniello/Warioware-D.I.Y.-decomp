/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransitionAndSetCursor_021e08d0 ov014_021e08d0_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CheckFileExistsWhenIdle target_0200604c
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTileBuffer target_02008d08
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define StartSlideInFromLeft target_0200f3b4
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define ShowControlWithParams target_02012198
#define SetModeIfChanged target_020176c4
#define IsValidArchiveHeader target_0202da58
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define DrawEditorPromptBackground target_02038ca0
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define ResetGlobalMask1E8 target_02038dd0
#define InitSceneMessageWindow target_02038de4
#define IncrementCounter target_02039d4c
#define InitSceneScriptControls target_02039d9c
#define IsSceneEnabled target_02039dbc
#define InitializeNameKeyboardLayout target_0203ac8c
#define ReleaseWidgetBuffers target_0203b2e8
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define CheckScriptSceneReady target_02046d6c
#define ReleaseSceneResources_021dfc24 target_021dfc24
#define OpenRecordSlotPicker target_021e0ae8
#define SetRecordSlotPickerVisibility target_021e180c
#define RefreshSelectedTab target_021e18a8
#define SelectRecordTabItem target_021e1c78
#define DrawSceneEditTextLabels_021e1dd8 target_021e1dd8
#define IsRecordSlotUsed target_021e2330
#define CopyRecordSlotData target_021e23e4
#define IsRecordTabAvailable target_021e25fc
#define IsSceneModeFlagSet_021e2648 target_021e2648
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
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e277c;
extern M2C_UNK target_021e2c00;
extern M2C_UNK target_021e2c98;
extern M2C_UNK target_021e395c;
extern M2C_UNK target_021e3968;
extern M2C_UNK target_021e3974;
extern M2C_UNK target_021e3980;
extern M2C_UNK target_021e39a8;
extern M2C_UNK target_021e39b4;
extern M2C_UNK target_021e39c0;
extern M2C_UNK target_021e39cc;
extern s32 InitCanvasSurface();
extern s32 ReleaseImageBuffer();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 PlaySoundEffect();
extern s32 StartScreenFadeOnce();
extern s32 ResetMenuSoundState();
extern s32 CheckFileExistsWhenIdle();
extern s32 LoadBackgroundDefault();
extern s32 LoadBgPaletteSlot();
extern s32 LoadCharacterGraphicsFile();
extern s32 AllocateTileBuffer();
extern s32 ReleaseTileBuffer();
extern s32 FillTilemapRange();
extern s32 LoadScreenTilemap();
extern s32 ResetBackgroundLayers();
extern s32 ReloadBackgroundPalettes();
extern s32 SetSpriteAnimationIndex();
extern s32 LoadSceneCharResource();
extern s32 LoadAndRegisterPaletteFile();
extern s32 LoadAndRegisterTextureFile();
extern s32 LoadMessageBank();
extern s32 FreeResourceSlot();
extern s32 GetMessageString();
extern s32 SeekControlAnimationToEnd();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 SetAnimationCallback();
extern s32 MoveControlToControl();
extern s32 MoveSpriteToObjectPos();
extern s32 RestartControlAnimation();
extern s32 StartSlideInFromLeft();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetSpriteAnimParams();
extern s32 SetEntryAnimation();
extern s32 SelectNodeEntry();
extern s32 SetWidgetHandler();
extern s32 AttachSpriteWidgetWithCallbacks();
extern s32 ShowControlWithParams();
extern s32 SetModeIfChanged();
extern s32 IsValidArchiveHeader();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 ConfigurePromptActions_02038290();
extern s32 SizePromptToText();
extern s32 DrawEditorPromptBackground();
extern s32 UpdateSceneLayerScroll();
extern s32 UpdateScrollWithSpeedButton();
extern s32 ScrollBackgroundStep();
extern s32 ResetGlobalMask1E8();
extern s32 InitSceneMessageWindow();
extern s32 IncrementCounter();
extern s32 InitSceneScriptControls();
extern s32 IsSceneEnabled();
extern s32 InitializeNameKeyboardLayout();
extern s32 ReleaseWidgetBuffers();
extern s32 HideControlAndRefresh();
extern s32 InitSceneScriptSpriteControl();
extern s32 CheckScriptSceneReady();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c10;
extern s32 target_021a2c18;
extern s32 target_021a2c24;
extern s32 target_021a2c28;
extern s32 target_021a5d24;
extern s32 target_021b5d24;
extern s32 target_021defd8();
extern s32 ReleaseSceneResources_021dfc24();
extern s32 OpenRecordSlotPicker();
extern s32 SetRecordSlotPickerVisibility();
extern s32 RefreshSelectedTab();
extern s32 SelectRecordTabItem();
extern s32 DrawSceneEditTextLabels_021e1dd8();
extern s32 target_021e1f4c();
extern s32 IsRecordSlotUsed();
extern s32 CopyRecordSlotData();
extern s32 IsRecordTabAvailable();
extern s32 IsSceneModeFlagSet_021e2648();
extern s32 target_021e273c;
extern s32 target_021e27bc;
extern s32 target_021e283c;
extern s32 target_021e2e9c;
extern s32 target_021e2f1c;
extern s32 target_021e2f9c;
extern s32 target_021e30a4;
extern s32 target_021e335c;
extern s32 target_021e345c;
extern s32 target_021e369c;
extern s32 target_021e398c;
extern s32 target_021e3998;
extern s32 target_021e39e0;
extern s32 target_021e39f4;
extern s32 target_021e3a08;
extern u8 target_021a2b6e;

void StartTransitionAndSetCursor_021e08d0(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    RestartControlAnimation(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2c00, s32 *, 0x100);
        point.y = VOL_FIELD(&target_021e2c00, s32 *, 0x104) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
}
