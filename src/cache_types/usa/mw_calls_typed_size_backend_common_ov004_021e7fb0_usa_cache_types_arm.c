/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuTransitionOnce ov004_021e7fb0_usa_cache_types
#define ResetMenuSoundState target_02005f8c
#define ActivateButtonAndPlaySound target_02037bd4
#define GetSceneActorPositionIndex target_021ef6ec
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define ValidateRecordChecksum target_0202d95c
#define IsValidArchiveHeader target_0202da58
#define IsObjectSlotUsed target_02030964
#define GetObjectFrameTile target_020310dc
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define FindTransferRecordSlot target_02202ae0
#define GetEditorTimelineScale target_02206258
#define GetMessageString target_0200c3cc
#define GetTouchHistoryEntry target_02005950
#define GetObjectFrameTileCount target_0203127c
#define LoadAndRegisterPaletteFile target_0200b288
#define RegisterPaletteFromData target_0200b2f4
#define LoadAndRegisterTextureFile target_0200b360
#define RegisterTextureFromData target_0200b3cc
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetObjectAnimationByte target_02030fec
#define ReadTransferDateField target_021efdc0
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define SetMasterVolume target_0200620c
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define FreeResourceSlot target_0200c390
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SetEntryAnimation target_02011960
#define StartSoundStreamIfInactive target_020183a4
#define StopSoundStreamIfActive target_020183dc
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define InitTempoTiming target_020346e8
#define DestroySceneWidgetResources target_02035ad4
#define AnimatePromptTextFromTable target_02037cf8
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorIdleTimer target_02039d3c
#define ReleaseWidgetBuffers target_0203b2e8
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define PlayRecordInstrumentSelection target_021e2670
#define RefreshVisibleRecordRows target_021e2c84
#define SetSceneControlsVisibility_021e3020 target_021e3020
#define AssignVisibleRecordRows target_021e3360
#define UpdateRecordPlaybackClock target_021e3468
#define SetRecordTempoAnimation target_021e3640
#define ClampInt_021e4fac target_021e4fac
#define ShuffleIndexArray target_021e5384
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define UpdatePlayheadSprites target_021eb160
#define ClampS16_021eb858 target_021eb858
#define MuteSoundChannels target_021ebda8
#define SetScenePanelVisibility target_021ef674
#define SetSceneActorPairPosition target_021ef748
#define InitFourSlotsInvalid target_021efe84
#define ProcessTransferStateTable target_021efea0
#define RestoreEditorBackgroundLayers target_021f840c
#define FillChordRootRhythmTrack target_021f9f20
#define FillSoundPercussionRows target_021fa018
#define RefreshEditorRangeControls target_021fb614
#define ResetEditorPanelControlVisibility target_021fc9c0
#define GetTransferRecordDateAndApply target_02201554
#define GetTransferRecordDateAndApplyAlt target_02201664
#define SetTransferSelectionControlVisibility target_02201cac
#define SetTransferSelectionPreview target_02201e48
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ActivateEditorPanel_02203c30 target_02203c30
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
extern s16 GetSceneActorPositionIndex();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 CheckFileExistsWhenIdle();
extern s32 ValidateRecordChecksum();
extern s32 IsValidArchiveHeader();
extern s32 IsObjectSlotUsed();
extern s32 GetObjectFrameTile();
extern s32 GetObjectAnimationByte16();
extern s32 GetObjectFrameTiles_02031498();
extern s32 FindTransferRecordSlot();
extern s32 GetEditorTimelineScale();
extern s8 * GetMessageString();
extern u16 * GetTouchHistoryEntry();
extern u16 GetObjectFrameTileCount();
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * RegisterPaletteFromData();
extern u32 * LoadAndRegisterTextureFile();
extern u32 * RegisterTextureFromData();
extern u32 ReadRuleBits();
extern u32 ClampUnsigned_021e389c();
extern u64 _s32_div_f();
extern u64 RuntimeU32Div();
extern u8 target_01ffe200[];
extern u8 GetObjectAnimationByte();
extern u8 target_020c0b60[];
extern u8 target_020c0b70[];
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b3c[];
extern u8 target_021a2c40[];
extern u8 target_021cad24[];
extern u8 target_021e76ec[];
extern u8 target_021ecf68[];
extern u8 target_021ecf94[];
extern u8 target_021ed340[];
extern u8 target_021ed7d4[];
extern u8 target_021eee2c[];
extern u8 target_021ef900[];
extern u8 target_021ef908[];
extern u8 target_021efa8c[];
extern u8 target_021efad4[];
extern u8 target_021efca4[];
extern u8 target_021efd30[];
extern u8 ReadTransferDateField[];
extern u8 target_021f03f4[];
extern u8 target_021f0400[];
extern u8 target_021f0410[];
extern u8 target_02207820[];
extern u8 target_0221bf24[];
extern u8 target_0221c3a0[];
extern u8 target_0221c63c[];
extern u8 target_0221c8e0[];
extern u8 target_0223cecc[];
extern u8 target_0223d5b0[];
extern u8 target_0223db3c[];
extern u8 target_0223dfa0[];
extern u8 target_022465c8[];
extern u8 target_02246c14[];
extern void InitCanvasSurface();
extern void ReleaseImageBuffer();
extern void FillBufferRange();
extern void CopyTilesWithDefault();
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void PlaySoundEffect();
extern void ResetMenuSoundState();
extern void SetMasterVolume();
extern void ReleaseTileBuffer();
extern void FillTilemapRange();
extern void CopyTilemapRectangle();
extern void LoadScreenTilemap();
extern void SetSpriteAnimationIndex();
extern void SetAnimationIfChanged();
extern void FreeResourceSlot();
extern void SetControlVisibility();
extern void MoveControlToControl();
extern void SetEntryAnimation();
extern void StartSoundStreamIfInactive();
extern void StopSoundStreamIfActive();
extern void UpdateEditorObjectAnimationRecord();
extern void InitTempoTiming();
extern void DestroySceneWidgetResources();
extern void ActivateButtonAndPlaySound();
extern void AnimatePromptTextFromTable();
extern void DrawEditorPromptBackground();
extern void ResetEditorIdleTimer();
extern void ReleaseWidgetBuffers();
extern void MemFill32();
extern void MemCopy32();
extern void PlayRecordInstrumentSelection();
extern void RefreshVisibleRecordRows();
extern void SetSceneControlsVisibility_021e3020();
extern void AssignVisibleRecordRows();
extern void UpdateRecordPlaybackClock();
extern void SetRecordTempoAnimation();
extern void ClampInt_021e4fac();
extern void ShuffleIndexArray();
extern void CopyTrackSettingsFromEditor();
extern void PlaySoundEditorOpenCloseSound();
extern void UpdatePlayheadSprites();
extern void ClampS16_021eb858();
extern void MuteSoundChannels();
extern void SetScenePanelVisibility();
extern void SetSceneActorPairPosition();
extern void InitFourSlotsInvalid();
extern void ProcessTransferStateTable();
extern void RestoreEditorBackgroundLayers();
extern void FillChordRootRhythmTrack();
extern void FillSoundPercussionRows();
extern void RefreshEditorRangeControls();
extern void ResetEditorPanelControlVisibility();
extern void GetTransferRecordDateAndApply();
extern void GetTransferRecordDateAndApplyAlt();
extern void SetTransferSelectionControlVisibility();
extern void SetTransferSelectionPreview();
extern void ShowSlidingEditorControl_022032e4();
extern void ActivateEditorPanel_02203c30();

void StartMenuTransitionOnce(signed char *arg0,undefined *arg1)

{
  if (*(int *)(arg0 + 0x2b44) == 0) {
    ActivateButtonAndPlaySound(arg0,arg1,'\0',1,0);
    *(undefined4 *)(arg0 + 0x2b44) = *(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x20);
    arg0[0x2b42] = 0xee;
    ResetMenuSoundState((undefined *)((u32)target_020ca010),0x10);
  }
  return;
}
