/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleButtonRestartAnimation ov008_021e1614_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetSpriteTileNumber target_0200aa84
#define GetSaveRecordSize target_0202d410
#define IsValidArchiveHeader target_0202da58
#define InitBlankRecordType1 target_02031f18
#define IsRecordTrackInUse target_02032090
#define InitBlankRecordType2 target_020320e8
#define GetRecordSlotData target_02032274
#define DrawGlyphToImageBuffer target_02039a64
#define IsStorageFlag2Clear target_02039df4
#define ValidateTextEditorLines target_0203cd60
#define GetMessageString target_0200c3cc
#define GetRecordSlotHalfword target_0202a3f0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define OpenSceneModePrompt_021e63e0 target_021e63e0
#define InitCanvasSurface target_01ff82f0
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CallIfEnabled target_020075e0
#define LoadSceneResourceDefault target_02007a58
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTileBuffer target_02008d08
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define StartAnimationSimple target_0200d730
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define PushControlAnimationKeyframe target_0200d840
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define StartSlideInFromLeft target_0200f3b4
#define SetWidgetPositionX target_0200f5e0
#define SetWidgetPositionY target_0200f610
#define StartSlideInDiagonal target_0200f640
#define SetControlOffsetYAndRefresh target_0200f67c
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define SetModeIfChanged target_020176c4
#define SetRecordSlotHalfword target_0202a3dc
#define CopyFromSaveSubBuffer target_0202b244
#define AllocAndLoadSceneBuffer target_0202b26c
#define FreeSaveDataBuffer target_0202b2c0
#define CommitSaveWithWorkerSync target_0202c25c
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define InitMicrogameArchive target_0202e96c
#define ClearAndInitTrackData target_02031ebc
#define ClearBuffer3800_020320d0 target_020320d0
#define InitializeScenePromptControls target_02035678
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define DrawEditorPromptBackground target_02038ca0
#define InitSceneMessageWindow target_02038de4
#define InitializeNameKeyboardLayout target_0203ac8c
#define ResetTextEditorState target_0203b330
#define WriteEditedText_0203b55c target_0203b55c
#define MemCopy32 target_020955c4
#define MemCopyAsm target_020956d8
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define OpenCategorySelectionScreen target_021dfd6c
#define DrawRecordSlotTextAlt target_021e2b20
#define DrawRecordSlotText target_021e2bc4
#define RefreshSelectedRecordPreview target_021e2d8c
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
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
extern s32 GetSpriteShapeSizeIndex();
extern s32 GetSpriteTileNumber();
extern s32 GetSaveRecordSize();
extern s32 IsValidArchiveHeader();
extern s32 InitBlankRecordType1();
extern s32 IsRecordTrackInUse();
extern s32 InitBlankRecordType2();
extern s32 GetRecordSlotData();
extern s32 DrawGlyphToImageBuffer();
extern s32 IsStorageFlag2Clear();
extern s32 ValidateTextEditorLines();
extern s8 * GetMessageString();
extern u16 GetRecordSlotHalfword();
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u8 target_020c0b5c[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_0219f920[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a2760[];
extern u8 target_021a2b78[];
extern u8 target_021a2bb4[];
extern u8 target_021a2bec[];
extern u8 target_021a2bf0[];
extern u8 target_021a2c24[];
extern u8 target_021a2c34[];
extern u8 target_021a2d24[];
extern u8 target_021a2d4c[];
extern u8 target_021a2d5f[];
extern u8 target_021a33da[];
extern u8 target_021b5d24[];
extern u8 target_021b5d40[];
extern u8 target_021b5e14[];
extern u8 target_021c3d24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021cb854[];
extern u8 target_021e37c8[];
extern u8 target_021e39c8[];
extern u8 target_021e3e48[];
extern u8 target_021e46c8[];
extern u8 target_021e5540[];
extern u8 target_021e5b64[];
extern u8 target_021e5c64[];
extern u8 target_021e5da4[];
extern u8 target_021e5da6[];
extern u8 target_021e5da8[];
extern u8 target_021e6064[];
extern u8 target_021e63a4[];
extern u8 target_021e63b0[];
extern u8 target_021e63c0[];
extern u8 target_021e63d0[];
extern u8 OpenSceneModePrompt_021e63e0[];
extern u8 target_021e63f0[];
extern u8 target_021e6400[];
extern u8 target_021e6410[];
extern u8 target_021e6420[];
extern u8 target_021e6434[];
extern u8 target_021e6448[];
extern u8 target_021e6458[];
extern u8 target_021e6468[];
extern u8 target_021e6474[];
extern u8 target_021e6488[];
extern u8 target_021e649c[];
extern u8 target_021e64b0[];
extern void InitCanvasSurface();
extern void CopyTilesWithDefault();
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void DestructSceneBase();
extern void ApplyDisplaySettings();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void StartScreenFadeOnce();
extern void ResetMenuSoundState();
extern void CallIfEnabled();
extern void LoadSceneResourceDefault();
extern void LoadBackgroundDefault();
extern void LoadBgPaletteSlot();
extern void LoadCharacterGraphicsFile();
extern void AllocateTileBuffer();
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void ResetBackgroundLayers();
extern void ReloadBackgroundPalettes();
extern void LoadSceneCharResource();
extern void LoadMessageBank();
extern void StartAnimationSimple();
extern void StartWidgetMotionDefault();
extern void UpdateAnimationTimer();
extern void PushControlAnimationKeyframe();
extern void EnableButtonAndRefresh();
extern void CloseControlIfOpen();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetControlPositionAndRefresh();
extern void MoveControlToControl();
extern void MoveWidgetToAbsolutePositionAlt();
extern void MoveSpriteToObjectPos();
extern void RestartControlAnimation();
extern void StartSlideInFromLeft();
extern void SetWidgetPositionX();
extern void SetWidgetPositionY();
extern void StartSlideInDiagonal();
extern void SetControlOffsetYAndRefresh();
extern void AttachChildToVector_02010eb0();
extern void AttachSpriteWidgetToVector();
extern void SetSpriteAnimParams();
extern void SetEntryAnimation();
extern void ShowControlWithParams();
extern void SetModeIfChanged();
extern void SetRecordSlotHalfword();
extern void CopyFromSaveSubBuffer();
extern void AllocAndLoadSceneBuffer();
extern void FreeSaveDataBuffer();
extern void CommitSaveWithWorkerSync();
extern void ClearAndInitRecord_0202e7c0();
extern void InitMicrogameArchive();
extern void ClearAndInitTrackData();
extern void ClearBuffer3800_020320d0();
extern void InitializeScenePromptControls();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptWindow_02038514();
extern void SizePromptToText();
extern void DrawEditorPromptBackground();
extern void InitSceneMessageWindow();
extern void InitializeNameKeyboardLayout();
extern void ResetTextEditorState();
extern void WriteEditedText_0203b55c();
extern void MemCopy32();
extern void MemCopyAsm();
extern void ReleaseSceneResources_021dfc30();
extern void OpenCategorySelectionScreen();
extern void DrawRecordSlotTextAlt();
extern void DrawRecordSlotText();
extern void RefreshSelectedRecordPreview();
extern void FocusSelectedRecordSlot();
extern void DrawRecordSlotEntry();

void HandleButtonRestartAnimation(undefined *arg0,undefined *arg1)

{
  int iVar1;
  
  ActivateButtonAndPlaySound(arg0,arg1,'\0',1,0);
  SetAnimationActive(arg0 + 0x237ec,0);
  SetAnimationActive(arg0 + 0x23dac,0);
  SetAnimationActive(arg0 + 0x23f1c,0);
  SetAnimationActive(arg0 + 0x2492c,1);
  SetAnimationActive(arg0 + 0x247bc,1);
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  arg0[0x58] = arg0[0x58] | 0x80;
  RestartControlAnimation(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e5540+0x100));
      point.y = ((*(s32 *)(target_021e5540+0x104))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  return;
}
