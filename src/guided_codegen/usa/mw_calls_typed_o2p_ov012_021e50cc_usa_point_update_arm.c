/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationPromptButton ov012_021e50cc_usa_point_update
#define GetMessageString target_0200c3cc
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawEditorPromptBackground target_02038ca0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define GetSpriteTileNumber target_0200aa84
#define DuplicateMicrogameObject target_0202f00c
#define CopyMicrogameObjectRules target_0202ff04
#define IsObjectSlotUsed target_02030964
#define HasExtendedRuleTime target_02030de4
#define ClearObjectNameEntry target_02030f94
#define GetObjectNameString target_02031018
#define CountObjectAnimations target_02031408
#define GetObjectAnimationByte16 target_02031458
#define IsMicrogameObjectNameTaken target_0203187c
#define IsSceneEnabled target_02039dbc
#define CheckScriptSceneReady target_02046d6c
#define NNS_G2dFontInitAuto target_02089fc4
#define ExpandTextMarkers target_0200c084
#define GetObjectTotalCapacity target_02031188
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SeekControlAnimationToEnd target_0200e360
#define SetStageLayerBlendLevel target_021ed250
#define ShowTransferSelectionPrompt target_021ee190
#define SetPrimarySceneVariant target_021ef200
#define DestructImageBuffer target_01ff81fc
#define FreeTextStringBuffer target_0200c05c
#define ClearTextFieldTerminator target_020315e4
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawGlyphWithDefault target_01ff8724
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define CopyTilesWithDefault2 target_01ff8898
#define LoadFile target_02001304
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define InitTextStringBuffer target_0200c034
#define SetMessageArg target_0200c250
#define LoadMessageBank target_0200c2e0
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define SetupScrollerNoOffset target_0200f388
#define StartSlideInFromLeft target_0200f3b4
#define SetControlOffsetX target_0200f520
#define SetBgScrollY target_0200f580
#define SetWidgetPositionX target_0200f5e0
#define SetControlOffsetYAndRefresh target_0200f67c
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define SetModeIfChanged target_020176c4
#define InitTempoTiming target_020346e8
#define ComputeMusicPlaybackPosition target_02034728
#define InitializeScenePromptControls target_02035678
#define ApplyTextFieldBuffer target_02037518
#define DrawSpriteText_020376c4 target_020376c4
#define UpdatePaletteScrollAnimation target_020378f8
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define ShowSelectionPromptMessage target_02038ab8
#define OpenObjectFrameCopyPrompt_02038b48 target_02038b48
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define ResetGlobalMask1E8 target_02038dd0
#define InitSceneMessageWindow target_02038de4
#define DrawRemappedSpriteText target_02039bd8
#define IncrementCounter target_02039d4c
#define InitSceneScriptControls target_02039d9c
#define ResetTextEditorState target_0203b330
#define WriteEditedText_0203b55c target_0203b55c
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define ReleaseSceneResources_021e18f4 target_021e18f4
#define ResetCreationPreviewControls target_021e2acc
#define ShowCreationModePanel target_021e3f2c
#define CreateMicrogamePreviewRuntime target_021e7014
#define DrawEditorTextFieldSprites target_021e74ec
#define DrawCreatorNameText target_021e7594
#define RenderObjectThumbnail target_021e75e4
#define DrawCreationModeBackgrounds target_021e787c
#define SetSpriteAnimationFromGlobalOffset target_021e7c48
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define RefreshObjectSlotButtons target_021e8460
#define SetCreationCapacitySprite target_021e87d4
#define SetCreationPreviewSprite target_021e88a0
#define DrawSongOverviewNotes target_021e8c5c
#define PositionSongPreviewCursor target_021e904c
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
#define UpdateCreationModeWidgets target_021e9768
#define RefreshCreationModeScreen target_021e9884
#define StartSongTrackPreview target_021e9bf4
#define ApplyMusicTrackParams target_021e9cc0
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 LoadCanvasCharFileWithFormat();
extern s32 CheckFileExistsWhenIdle();
extern s32 GetSpriteTileNumber();
extern s32 DuplicateMicrogameObject();
extern s32 CopyMicrogameObjectRules();
extern s32 IsObjectSlotUsed();
extern s32 HasExtendedRuleTime();
extern s32 ClearObjectNameEntry();
extern s32 GetObjectNameString();
extern s32 CountObjectAnimations();
extern s32 GetObjectAnimationByte16();
extern s32 IsMicrogameObjectNameTaken();
extern s32 IsSceneEnabled();
extern s32 CheckScriptSceneReady();
extern s32 NNS_G2dFontInitAuto();
extern s8 * ExpandTextMarkers();
extern s8 * GetMessageString();
extern u16 GetObjectTotalCapacity();
extern u16 GetObjectAnimationCapacity();
extern u16 GetFreeObjectTileCount();
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u32 SeekControlAnimationToEnd();
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a2760[];
extern u8 target_021a2b66[];
extern u8 target_021a2c24[];
extern u8 target_021a2c98[];
extern u8 target_021a2ca8[];
extern u8 target_021a2cb0[];
extern u8 target_021a5d24[];
extern u8 target_021a5d40[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021ea1d8[];
extern u8 target_021ea218[];
extern u8 target_021ea258[];
extern u8 target_021ea2d8[];
extern u8 target_021ea3d8[];
extern u8 target_021ea4d8[];
extern u8 target_021ea5d8[];
extern u8 target_021ea6d8[];
extern u8 target_021ea918[];
extern u8 target_021eab58[];
extern u8 target_021eb018[];
extern u8 target_021eb8d8[];
extern u8 target_021ecd00[];
extern u8 target_021ed170[];
extern u8 SetStageLayerBlendLevel[];
extern u8 target_021ed2d0[];
extern u8 target_021ed350[];
extern u8 target_021ed458[];
extern u8 target_021ed518[];
extern u8 target_021ed7d0[];
extern u8 target_021ed8d0[];
extern u8 target_021ed9d0[];
extern u8 target_021edb50[];
extern u8 target_021edcd0[];
extern u8 ShowTransferSelectionPrompt[];
extern u8 target_021ee910[];
extern u8 target_021ef1d0[];
extern u8 target_021ef1dc[];
extern u8 target_021ef1e8[];
extern u8 target_021ef1f4[];
extern u8 SetPrimarySceneVariant[];
extern u8 target_021ef20c[];
extern u8 target_021ef21c[];
extern u8 target_021ef22c[];
extern u8 target_021ef23c[];
extern u8 target_021ef24c[];
extern u8 target_021ef25c[];
extern u8 target_021ef26c[];
extern u8 target_021ef278[];
extern u8 target_021ef284[];
extern u8 target_021ef290[];
extern u8 target_021ef2a4[];
extern u8 target_021ef2bc[];
extern u8 target_021ef2d0[];
extern u8 target_021ef2e4[];
extern u8 target_021ef2f8[];
extern u8 target_021ef30c[];
extern u8 target_021ef320[];
extern u8 target_021ef328[];
extern u8 target_021ef33c[];
extern void * DestructImageBuffer();
extern void * FreeTextStringBuffer();
extern void * ClearTextFieldTerminator();
extern void ConstructImageBuffer();
extern void InitCanvasSurface();
extern void FillBufferRange();
extern void DrawGlyphWithDefault();
extern void QueueCanvasToVramDmaCopy();
extern void CopyTilesWithDefault2();
extern void LoadFile();
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void ApplyDisplaySettings();
extern void PlaySoundEffect();
extern void StartScreenFadeOnce();
extern void LoadBackgroundDefault();
extern void LoadBgPaletteSlot();
extern void LoadCharacterGraphicsFile();
extern void SetSceneLayerParams();
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void ResetBackgroundLayers();
extern void SetSpriteAnimationIndex();
extern void LoadSceneCharResource();
extern void InitTextStringBuffer();
extern void SetMessageArg();
extern void LoadMessageBank();
extern void ClearFlagAndRefresh_0200d49c();
extern void StartAnimationSimple();
extern void UpdateAnimationTimer();
extern void EnableButtonAndRefresh();
extern void CloseControlIfOpen();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetAnimationCallback();
extern void MoveControlToControl();
extern void MoveWidgetToAbsolutePositionAlt();
extern void MoveSpriteToObjectPos();
extern void RestartControlAnimation();
extern void SetupScrollerNoOffset();
extern void StartSlideInFromLeft();
extern void SetControlOffsetX();
extern void SetBgScrollY();
extern void SetWidgetPositionX();
extern void SetControlOffsetYAndRefresh();
extern void AttachChildToVector_02010eb0();
extern void AttachSpriteWidgetToVector();
extern void SetSpriteAnimParams();
extern void SetEntryAnimation();
extern void SelectNodeEntry();
extern void SetWidgetHandler();
extern void AttachSpriteWidgetWithCallbacks();
extern void SetModeIfChanged();
extern void InitTempoTiming();
extern void ComputeMusicPlaybackPosition();
extern void InitializeScenePromptControls();
extern void ApplyTextFieldBuffer();
extern void DrawSpriteText_020376c4();
extern void UpdatePaletteScrollAnimation();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038514();
extern void SizePromptToText();
extern void ShowSelectionPromptMessage();
extern void OpenObjectFrameCopyPrompt_02038b48();
extern void DrawEditorPromptBackground();
extern void UpdateSceneLayerScroll();
extern void UpdateScrollWithSpeedButton();
extern void ScrollBackgroundStep();
extern void ResetGlobalMask1E8();
extern void InitSceneMessageWindow();
extern void DrawRemappedSpriteText();
extern void IncrementCounter();
extern void InitSceneScriptControls();
extern void ResetTextEditorState();
extern void WriteEditedText_0203b55c();
extern void HideControlAndRefresh();
extern void InitSceneScriptSpriteControl();
extern void ReleaseSceneResources_021e18f4();
extern void ResetCreationPreviewControls();
extern void ShowCreationModePanel();
extern void CreateMicrogamePreviewRuntime();
extern void target_021e7318();
extern void DrawEditorTextFieldSprites();
extern void DrawCreatorNameText();
extern void RenderObjectThumbnail();
extern void DrawCreationModeBackgrounds();
extern void SetSpriteAnimationFromGlobalOffset();
extern void RefreshCreationModeStatusDisplay();
extern void RefreshObjectSlotButtons();
extern void SetCreationCapacitySprite();
extern void SetCreationPreviewSprite();
extern void target_021e896c();
extern void DrawSongOverviewNotes();
extern void PositionSongPreviewCursor();
extern void target_021e914c();
extern void UpdateObjectCapacityAnimation();
extern void UpdateSlotCountDigits();
extern void UpdateCreationModeWidgets();
extern void RefreshCreationModeScreen();
extern void StartSongTrackPreview();
extern void ApplyMusicTrackParams();

void ShowCreationPromptButton(undefined *arg0,int arg1)

{
  int iVar1;
  undefined *arg2;
  
  ActivateButtonAndPlaySound(arg0,(undefined *)arg1,'\0',1,0);
  MoveWidgetToAbsolutePositionAlt(arg0 + 0xd6f4,0,0,8,'\x04');
  SetAnimationActive(arg0 + 0xd6f4,0);
  arg2 = GetMessageString((undefined *)((u32)target_021a2760),0xa0017);
  DrawEditorPromptBackground(arg0,arg0 + 0x2578,(int)arg2);
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  arg0[0x58] = arg0[0x58] | 0x80;
  RestartControlAnimation(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ecd00+0x160));
      point.y = ((*(s32 *)(target_021ecd00+0x164))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  return;
}
