/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPromptAnimAndPosition ov015_021e0a70_usa_point_update
#define ShowControlWithParams target_02012198
#define InitEntryDetailPanel target_021e3adc
#define StartMenuCursorTransition target_021e3b28
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define RequestSceneMode target_02002298
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CheckFileExistsWhenIdle target_0200604c
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define SetSceneLayerParams target_02008ddc
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetupScrollerNoOffset target_0200f388
#define StartSlideInFromLeft target_0200f3b4
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define InitPreviewDescriptor target_02016854
#define ResetScrollState target_02017330
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define GetMenuSlotStatePrimary target_0202a4d8
#define AllocAndLoadSceneBuffer target_0202b26c
#define FreeSaveDataBuffer target_0202b2c0
#define LoadSaveRecordToBuffer target_0202be60
#define CommitSaveWithWorkerSync target_0202c25c
#define CopyObjectFrameTileRegion target_0202cfec
#define LookupModeTableA target_0202d284
#define IsValidArchiveHeader target_0202da58
#define ClearSceneFlagIfAllowed target_0202ed64
#define CopyObjectFrameTiles target_0202fd88
#define MarkRuleFrameSelected target_020307e8
#define CompareGameRecordData target_020308d8
#define IsSceneRecordSlotFree target_02030b08
#define CallInitializeScenePromptControls target_0203566c
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define DrawSpriteText_020375f0 target_020375f0
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_020386ec target_020386ec
#define SizePromptToText target_020388fc
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define InitSceneMessageWindow target_02038de4
#define IncrementCounter target_02039d4c
#define GetScenePromptConfig target_0203a2dc
#define ReleaseWidgetBuffers target_0203b2e8
#define WriteEditedText_0203b55c target_0203b55c
#define InitSceneScriptSpriteControl target_02046ca8
#define CheckScriptSceneReady target_02046d6c
#define InitCategorySceneDisplay target_021dee74
#define ReleasePreviewSceneResources target_021dfa90
#define RefreshCategoryTabVisuals target_021dfb9c
#define DrawSceneEditTextLabels_021e0d18 target_021e0d18
#define DrawRuleBackgroundPreview target_021e1088
#define PickRandomSceneVariant_021e13b8 target_021e13b8
#define RefreshRuleFrameIcons target_021e13f8
#define RenderRulePreviewLayers target_021e1860
#define UpdateRuleFrameControlVisibility target_021e1954
#define GetRuleFrameSizeCategory target_021e19c0
#define GetRuleFrameEntry target_021e1a2c
#define GetBoundedSceneEditorEntry target_021e1a48
#define FocusSelectedMenuSlot target_021e3584
#define RefreshScenePaletteWidgets target_021e3684
#define SizeRecordListScrollThumb target_021e3b00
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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e3040;
extern M2C_UNK target_021e3138;
extern M2C_UNK target_021e3ac4;
extern M2C_UNK target_021e3ad0;
extern M2C_UNK InitEntryDetailPanel;
extern M2C_UNK target_021e3ae8;
extern M2C_UNK target_021e3b1c;
extern M2C_UNK StartMenuCursorTransition;
extern M2C_UNK target_021e3b34;
extern M2C_UNK target_021e3b40;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 ReleaseImageBuffer();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 LoadTwoResources();
extern s32 RequestSceneMode();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 PlaySoundEffect();
extern s32 StartScreenFadeOnce();
extern s32 ResetMenuSoundState();
extern s32 CheckFileExistsWhenIdle();
extern s32 LoadSceneResourceDefault();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LoadBgPaletteSlot();
extern s32 LoadCharacterGraphicsFile();
extern s32 SetSceneLayerParams();
extern s32 ReleaseTileBuffer();
extern s32 FillTilemapRange();
extern s32 LoadTileResourceAt();
extern s32 LoadScreenTilemap();
extern s32 ResetBackgroundLayers();
extern s32 SetSpriteAnimationIndex();
extern s32 LoadSceneCharResource();
extern s32 LoadAndRegisterPaletteFile();
extern s32 LoadAndRegisterTextureFile();
extern s32 LoadMessageBank();
extern s32 FreeResourceSlot();
extern s32 GetMessageString();
extern s32 EnableButtonAndRefresh();
extern s32 CloseControlIfOpen();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 SetAnimationCallback();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 RestartControlAnimation();
extern s32 SetupScrollerNoOffset();
extern s32 StartSlideInFromLeft();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetSpriteAnimParams();
extern s32 SelectNodeEntry();
extern s32 SetWidgetHandler();
extern s32 AttachSpriteWidgetWithCallbacks();
extern s32 ShowControlWithParams();
extern s32 InitPreviewDescriptor();
extern s32 ResetScrollState();
extern s32 SetWidgetByteA6DIfPrimary();
extern s32 GetMenuSlotStatePrimary();
extern s32 AllocAndLoadSceneBuffer();
extern s32 FreeSaveDataBuffer();
extern s32 LoadSaveRecordToBuffer();
extern s32 CommitSaveWithWorkerSync();
extern s32 CopyObjectFrameTileRegion();
extern s32 LookupModeTableA();
extern s32 IsValidArchiveHeader();
extern s32 ClearSceneFlagIfAllowed();
extern s32 CopyObjectFrameTiles();
extern s32 MarkRuleFrameSelected();
extern s32 CompareGameRecordData();
extern s32 IsSceneRecordSlotFree();
extern s32 CallInitializeScenePromptControls();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 DrawSpriteText_020375f0();
extern s32 ActivateButtonAndPlaySound();
extern s32 ConfigurePromptActions_02038290();
extern s32 ConfigurePromptWindow_020386ec();
extern s32 SizePromptToText();
extern s32 UpdateSceneLayerScroll();
extern s32 UpdateScrollWithSpeedButton();
extern s32 InitSceneMessageWindow();
extern s32 IncrementCounter();
extern s32 GetScenePromptConfig();
extern s32 ReleaseWidgetBuffers();
extern s32 WriteEditedText_0203b55c();
extern s32 InitSceneScriptSpriteControl();
extern s32 CheckScriptSceneReady();
extern s32 target_020c0b68;
extern s32 target_020c0b6c;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2760;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c30;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s32 target_021a2cac;
extern s32 target_021b5d24;
extern s32 target_021cb86c;
extern s32 InitCategorySceneDisplay();
extern s32 ReleasePreviewSceneResources();
extern s32 RefreshCategoryTabVisuals();
extern s32 target_021e0a70();
extern s32 DrawSceneEditTextLabels_021e0d18();
extern s32 DrawRuleBackgroundPreview();
extern s32 PickRandomSceneVariant_021e13b8();
extern s32 RefreshRuleFrameIcons();
extern s32 RenderRulePreviewLayers();
extern s32 UpdateRuleFrameControlVisibility();
extern s32 GetRuleFrameSizeCategory();
extern s32 GetRuleFrameEntry();
extern s32 GetBoundedSceneEditorEntry();
extern s32 target_021e1c0c;
extern s32 target_021e1c8c;
extern s32 target_021e1d0c;
extern s32 target_021e1d8c;
extern s32 target_021e2dcc;
extern s32 target_021e3204;
extern s32 FocusSelectedMenuSlot;
extern s32 RefreshScenePaletteWidgets;
extern s32 target_021e3af4;
extern s32 SizeRecordListScrollThumb;
extern s32 target_021e3b0c;
extern s32 target_021e3b54;
extern s32 target_021e3b68;
extern s32 target_021e3b7c;
extern s8 target_021a2b63;
extern u8 *target_021c5d24;
extern void *target_021cb850;

void InitPromptAnimAndPosition(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x1606C), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, s32 *, 0x90);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x94) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x16120)) = point;
    }
}
