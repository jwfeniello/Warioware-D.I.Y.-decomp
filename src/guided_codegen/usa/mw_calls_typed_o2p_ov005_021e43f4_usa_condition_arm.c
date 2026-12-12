/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementTransferPageAndEnableSlots ov005_021e43f4_usa_condition
#define SetTransferSlotEnabled target_0220185c
#define DrawTransferMessageText target_021e452c
#define GetTransferContext_020263b8 target_020263b8
#define ReadFileIntoBuffer target_02001248
#define CheckFileExistsWhenIdle target_0200604c
#define IsChannelIdle target_0201dc28
#define Strlen_020ab40c target_020ab40c
#define StringDestruct target_020b18b4
#define StringReserve target_020b18dc
#define StringReplaceRange target_020b1ab8
#define GetMessageString target_0200c3cc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define GetPackedLength target_02203820
#define Transfer_GetByte31AA target_0202649c
#define UpdateMenuTextScroll target_020437b0
#define ActivateEditorPanel_02203d00 target_02203d00
#define CheckLessonWinAllThreeOn target_0220843c
#define ConstructSceneMenuControls target_0203a888
#define GetStringData target_021e3c0c
#define InitCanvasSurface target_01ff82f0
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define Alloc target_02002840
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define StartScreenFadeOnce target_02005f30
#define SetMasterVolume target_0200620c
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define StartSlideInVertical target_0200f5a4
#define SetWidgetPositionY target_0200f610
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetKeyboardOffsetX target_0200f790
#define SetKeyboardOffsetY target_0200f7ac
#define StartSlideInVerticalAlt target_0200f7ec
#define SetWidgetOffsetX target_0200f828
#define SetWidgetOffsetY target_0200f858
#define SetControlOffsetYAndRefreshAlt target_0200f888
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define InitializeScenePromptControls target_02035678
#define SetRect_0203734c target_0203734c
#define InitSceneFadeAnimation target_02039948
#define InitializeNameKeyboardLayout target_0203ac8c
#define SetPositionAndUpdate target_0203d88c
#define ConfigureMenuWidget target_02040a8c
#define LoadMenuBackgroundResources target_02040bd0
#define LoadMenuScreenResource target_02040c04
#define SetTextControl220 target_02042af0
#define SetTextControl224 target_02042b08
#define SetTextOffsetAndApply target_02042b20
#define SetTextControl22C target_02042b3c
#define SetTextControl230 target_02042b54
#define SetRecordSlotPointer target_02042b6c
#define SetMenuSpriteSlotPointer target_02042b98
#define SetTextControlLayout target_02042bc4
#define SetMenuSlotPointer target_02042bf4
#define SetField2AC target_02042c20
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define DrawTextDefaultFont target_0208b098
#define MI_StopDma target_0209528c
#define SetSpritePosition_021e3ba4 target_021e3ba4
#define SetScrollValueTop target_021e3bb0
#define SetScrollValueBottom_021e3bd0 target_021e3bd0
#define ClearThreeWords target_021e3bf0
#define ReplaceOwnedObject_021e3c24 target_021e3c24
#define InspectRelease target_021e3c58
#define SetTransferToggleState target_021e5cbc
#define SetModeIndicatorControlsVisibility target_021fa520
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define UpdateTransferDisplayBrightness target_021fb7d8
#define SetThreeControlsVisibility target_021fb894
#define SetTransferPromptCallback target_021fc004
#define StartTransferPromptAction target_021fc26c
#define SetTransferDialogText target_021fc71c
#define DrawSceneText_021fc840 target_021fc840
#define SetTransferSelectionAnimation target_021fce78
#define CloseTransferDialog target_021ff514
#define UpdateTransferConnectionActions target_021ffc6c
#define ConfigureTransferPrompt target_021fff34
#define UpdateTransferLocalClock target_02201128
#define SetupTransferButtonSprite target_022017e8
#define SetSpriteFlags target_02201844
#define DrawSceneText_02201974 target_02201974
#define UpdateTransferChoiceWidgets target_02201a5c
#define UpdateTransferRemainingCounter target_02201b84
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionControlVisibility target_02201cac
#define TickDelayedTransferSound target_02201d80
#define SetTransferSelectionPreview target_02201e48
#define HideTransferPanelControls4 target_02202574
#define SetTransferWidgetAnimations target_022025a8
#define ConfigureTransferTransition target_0220276c
#define StartTransferPromptAnimation target_02202800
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
extern M2C_UNK * GetTransferContext_020263b8();
extern s32 ReadFileIntoBuffer();
extern s32 CheckFileExistsWhenIdle();
extern s32 IsChannelIdle();
extern s32 Strlen_020ab40c();
extern s32 StringDestruct();
extern s32 StringReserve();
extern s32 StringReplaceRange();
extern s8 * GetMessageString();
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u32 target_0203f134();
extern u32 GetPackedLength();
extern u8 Transfer_GetByte31AA();
extern u8 UpdateMenuTextScroll();
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a0a38[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2b3c[];
extern u8 target_021a2b90[];
extern u8 target_021a2d5f[];
extern u8 target_021a4d24[];
extern u8 target_021cb82c[];
extern u8 target_022039e4[];
extern u8 target_02203a4a[];
extern u8 target_02203aac[];
extern u8 target_02203c18[];
extern u8 ActivateEditorPanel_02203d00[];
extern u8 target_02204fa0[];
extern u8 target_02205fa0[];
extern u8 target_02206000[];
extern u8 target_02206058[];
extern u8 target_02206188[];
extern u8 target_02206794[];
extern u8 target_022067d4[];
extern u8 target_02206814[];
extern u8 target_02206854[];
extern u8 target_02206894[];
extern u8 target_02206928[];
extern u8 target_022069a8[];
extern u8 target_02206a28[];
extern u8 target_02206c38[];
extern u8 target_02206cf8[];
extern u8 target_02206db8[];
extern u8 target_02207070[];
extern u8 target_02207630[];
extern u8 target_02207c30[];
extern u8 target_022082b0[];
extern u8 target_022082b4[];
extern u8 target_022082c0[];
extern u8 target_022082d0[];
extern u8 target_022082e0[];
extern u8 target_022082f0[];
extern u8 target_02208300[];
extern u8 target_02208310[];
extern u8 target_02208320[];
extern u8 target_02208330[];
extern u8 target_02208344[];
extern u8 target_02208354[];
extern u8 target_02208368[];
extern u8 target_0220837c[];
extern u8 target_02208384[];
extern u8 target_0220838c[];
extern u8 target_0220839c[];
extern u8 target_022083b0[];
extern u8 target_022083c4[];
extern u8 target_022083dc[];
extern u8 target_022083f0[];
extern u8 target_02208408[];
extern u8 target_0220841c[];
extern u8 target_02208428[];
extern u8 CheckLessonWinAllThreeOn[];
extern void * ConstructSceneMenuControls();
extern void * GetStringData();
extern void InitCanvasSurface();
extern void CopyTilesWithDefault();
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void Alloc();
extern void DestructSceneBase();
extern void ApplyDisplaySettings();
extern void StartScreenFadeOnce();
extern void SetMasterVolume();
extern void LoadBackgroundDefault();
extern void LoadBgPaletteSlot();
extern void LoadCharacterGraphicsFile();
extern void SetSceneLayerParams();
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void FillTilemapSequence();
extern void SetSpriteAnimationIndex();
extern void LoadSceneCharResource();
extern void LoadMessageBank();
extern void ClearFlagAndRefresh_0200d49c();
extern void StartWidgetMotion();
extern void UpdateAnimationTimer();
extern void SetControlVisibility();
extern void SetControlPositionAndRefresh();
extern void MoveWidgetToAbsolutePositionAlt();
extern void RestartControlAnimation();
extern void StartSlideInVertical();
extern void SetWidgetPositionY();
extern void SetControlOffsetYAndRefresh();
extern void SetKeyboardOffsetX();
extern void SetKeyboardOffsetY();
extern void StartSlideInVerticalAlt();
extern void SetWidgetOffsetX();
extern void SetWidgetOffsetY();
extern void SetControlOffsetYAndRefreshAlt();
extern void AttachChildToVector_02010eb0();
extern void AttachSpriteWidgetToVector();
extern void SetSpriteAnimParams();
extern void SetEntryAnimation();
extern void InitializeScenePromptControls();
extern void SetRect_0203734c();
extern void InitSceneFadeAnimation();
extern void InitializeNameKeyboardLayout();
extern void SetPositionAndUpdate();
extern void ConfigureMenuWidget();
extern void LoadMenuBackgroundResources();
extern void LoadMenuScreenResource();
extern void SetTextControl220();
extern void SetTextControl224();
extern void SetTextOffsetAndApply();
extern void SetTextControl22C();
extern void SetTextControl230();
extern void SetRecordSlotPointer();
extern void SetMenuSpriteSlotPointer();
extern void SetTextControlLayout();
extern void SetMenuSlotPointer();
extern void SetField2AC();
extern void CallLoadCanvasTextScreen();
extern void SetBackgroundControlValue();
extern void DrawTextDefaultFont();
extern void MI_StopDma();
extern void SetSpritePosition_021e3ba4();
extern void SetScrollValueTop();
extern void SetScrollValueBottom_021e3bd0();
extern void ClearThreeWords();
extern void ReplaceOwnedObject_021e3c24();
extern void InspectRelease();
extern void DrawTransferMessageText();
extern void SetTransferToggleState();
extern void SetModeIndicatorControlsVisibility();
extern void ConfigureTransferSceneLayers();
extern void ShowTransferModePanelLayout();
extern void UpdateTransferDisplayBrightness();
extern void SetThreeControlsVisibility();
extern void SetTransferPromptCallback();
extern void StartTransferPromptAction();
extern void SetTransferDialogText();
extern void DrawSceneText_021fc840();
extern void target_021fcbf4();
extern void SetTransferSelectionAnimation();
extern void CloseTransferDialog();
extern void UpdateTransferConnectionActions();
extern void ConfigureTransferPrompt();
extern void UpdateTransferLocalClock();
extern void SetupTransferButtonSprite();
extern void SetSpriteFlags();
extern void SetTransferSlotEnabled();
extern void DrawSceneText_02201974();
extern void UpdateTransferChoiceWidgets();
extern void UpdateTransferRemainingCounter();
extern void SetTransferPromptEnabled();
extern void SetTransferSelectionControlVisibility();
extern void TickDelayedTransferSound();
extern void SetTransferSelectionPreview();
extern void HideTransferPanelControls4();
extern void SetTransferWidgetAnimations();
extern void ConfigureTransferTransition();
extern void StartTransferPromptAnimation();

void DecrementTransferPageAndEnableSlots(undefined *arg0)

{
  if (*(int *)(arg0 + 0x25e0) == 1) {
    SetTransferSlotEnabled(arg0,0xd,1,0);
    SetTransferSlotEnabled(arg0,0xe,0,1);
  }
  if (0 < *(int *)(arg0 + 0x25e0)) {
    *(int *)(arg0 + 0x25e0) = *(int *)(arg0 + 0x25e0) + -1;
  }
  if (*(int *)(arg0 + 0x25e0) == 0) {
    {
        int choice;
        switch (arg0[0x25df]) {
        default:
            choice = 0;
            break;
        case 0:
            choice = 1;
            break;
        }
        SetTransferSlotEnabled(arg0, choice, 1, 0);
    }
    SetTransferSlotEnabled(arg0,0xe,0,1);
  }
  DrawTransferMessageText(arg0,0x700b2,0x700b0);
  arg0[0x264c] = arg0[0x264c] & ~0x80u;
  return;
}
