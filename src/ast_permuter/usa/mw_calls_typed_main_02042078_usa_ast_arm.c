/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutMenuPanelBackground main_02042078_usa_ast
#define RestartSpriteAnimation target_02042e00
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define LoadPaletteData target_02007a08
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define FillBackgroundLayerTiles target_02042a18
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define FillTileRectRange target_02009578
#define SetDefaultTextPosition target_02042454
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define InitSoundHandle target_02005b54
#define ReleaseTileBuffer target_02008dec
#define GetSpriteTileNumber target_0200aa84
#define MeasureTextLine target_0200b678
#define GetTextMaxLineWidth target_0200b738
#define LinearInterpolate target_0200c4b8
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructPromptSprite target_02039e10
#define GetCharacterSpriteWidth target_020406a0
#define ReadMessageGlyph target_02042ebc
#define ResetChildAndCounters target_02043d28
#define CanAdvanceEntryIndex target_02044aac
#define AnimatePanelGuideSpriteLeft target_02045294
#define AnimatePanelGuideSpriteRight target_020454a4
#define SetScenePanelState target_020456c8
#define GetTextPanelOffset target_02045cd4
#define ClampTextCursorRow target_02044d8c
#define ExpandTextMarkers target_0200c084
#define strcpy target_020ab428
#define ClampByteMax target_02043a90
#define SetRect_0203734c target_0203734c
#define GetInputStateByte810 target_020059d8
#define LoadPaletteFile_02007a6c target_02007a6c
#define SetMessageArg target_0200c250
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define UpdateChildWidgetsWithTime target_0200fef8
#define GetRecordBarChartValue target_02042d84
#define MeasureMessageWidth target_02042fa0
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetEntryTextChar target_0202a6a0
#define ConstructWidget_0200dc94 target_0200dc94
#define ResetMessageScrollState target_02045c94
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define CopyTilesWithDefault target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define ConstructPaletteResource target_02007930
#define LoadCharacterGraphicsFile target_020088e0
#define ConstructSceneControlBase target_02008c18
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define DrawOrientedTaggedText target_0200bf04
#define InitTextStringBuffer target_0200c034
#define StartWidgetMotionDefault target_0200d75c
#define PushWidgetKeyframes target_0200d91c
#define PushScenePanelKeyframes target_0200da28
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define DrawOrientedText target_020175e4
#define FormatTwoLineText target_0202d44c
#define LoadMenuScreenResource target_02040c04
#define LoadKeyboardTilemap target_02040c48
#define ApplyLayerScrollAndClip target_02040d04
#define DrawOffsetText target_02041740
#define SetEntryPointFromTableA target_020423c8
#define GetTextControlPos220 target_02042420
#define SetBackgroundTileRegion target_02042a60
#define DrawSpriteLabelText target_02042c28
#define ResetTextCursorRow target_02043d08
#define InitWidgetGroupCanvas target_0204436c
#define SelectMessageEntry target_02044bc4
#define UpdateMessageScrollPosition target_02044bfc
#define FlushPendingStreamIfNeeded target_02044db0
#define ScrollMessagePanel target_02044e04
#define MovePanelObjectByOffset target_0204585c
#define UploadSpriteFrame target_02045a08
#define FillScenePanelCanvasRows target_02045a5c
#define ComputeMessageScrollPosition target_02045c58
#define ClearTextRowBuffer target_0204645c
#define DrawTextDefaultFont target_0208b098
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define ConstructArrayElements target_020b5f70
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int ReleaseImageBuffer();
extern int LoadCanvasCharFileWithFormat();
extern int LoadTwoResources();
extern int InitSoundHandle();
extern int LoadPaletteData();
extern int GetSpriteShapeSizeIndex();
extern int ReleaseTileBuffer();
extern int GetBackgroundLayerIndex();
extern int GetSpriteTileNumber();
extern int MeasureTextLine();
extern int GetTextMaxLineWidth();
extern int LinearInterpolate();
extern int ConstructMenuControlBase();
extern int ConstructMenuControlBaseB();
extern int ConstructWidgetList_02011758();
extern int ConstructPromptSprite();
extern int GetCharacterSpriteWidth();
extern int FillBackgroundLayerTiles();
extern int ReadMessageGlyph();
extern int ResetChildAndCounters();
extern int CanAdvanceEntryIndex();
extern int AnimatePanelGuideSpriteLeft();
extern int AnimatePanelGuideSpriteRight();
extern int SetScenePanelState();
extern int GetTextPanelOffset();
extern short * ClampTextCursorRow();
extern signed char * ExpandTextMarkers();
extern signed char * strcpy();
extern u8 target_020b802c[];
extern u8 target_020b8030[];
extern u8 target_020b8034[];
extern u8 target_020b803c[];
extern u8 target_020b8050[];
extern u8 target_020b805c[];
extern u8 target_020b806e[];
extern u8 target_020b8080[];
extern u8 target_020b8086[];
extern u8 target_020b808c[];
extern u8 target_020b8092[];
extern u8 target_020b80a4[];
extern u8 target_020b80aa[];
extern u8 target_020b80d0[];
extern u8 target_020b80dc[];
extern u8 target_020b8158[];
extern u8 target_020b8198[];
extern u8 target_020b81d8[];
extern u8 target_020b8218[];
extern u8 target_020c1ff8[];
extern u8 target_020c209c[];
extern u8 target_020c20f0[];
extern u8 target_020c210c[];
extern u8 target_020c2164[];
extern u8 target_020c21b0[];
extern u8 target_020c21bc[];
extern u8 target_020c21d0[];
extern u8 target_020c21e4[];
extern u8 target_020c2218[];
extern u8 target_020c2244[];
extern u8 target_020c2860[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_0219f010[];
extern u8 target_021a0a30[];
extern u8 target_021a0a38[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern unsigned char * ClampByteMax();
extern unsigned int * SetRect_0203734c();
extern unsigned int GetInputStateByte810();
extern unsigned int LoadPaletteFile_02007a6c();
extern unsigned int SetMessageArg();
extern unsigned int GetAbsoluteX();
extern unsigned int GetAbsoluteY();
extern unsigned int UpdateChildWidgetsWithTime();
extern unsigned int GetRecordBarChartValue();
extern unsigned int MeasureMessageWidth();
extern unsigned long long _s32_div_f();
extern unsigned long long RuntimeU32Div();
extern unsigned short GetEntryTextChar();
extern void * ConstructWidget_0200dc94();
extern void * ResetMessageScrollState();
extern void ConstructImageBuffer();
extern void InitCanvasSurface();
extern void CopyTilesWithDefault();
extern void PlaySoundEffect();
extern void ConstructPaletteResource();
extern void LoadCharacterGraphicsFile();
extern void ConstructSceneControlBase();
extern void FillTilemapRange();
extern void CopyTilemapRectangle();
extern void LoadScreenTilemap();
extern void FillTileRectRange();
extern void FillTilemapSequence();
extern void DrawOrientedTaggedText();
extern void InitTextStringBuffer();
extern void StartWidgetMotionDefault();
extern void StartWidgetMotion();
extern void UpdateAnimationTimer();
extern void PushWidgetKeyframes();
extern void PushScenePanelKeyframes();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SaveWidgetPositionAndReset();
extern void MoveWidgetToAbsolutePositionAlt();
extern void SetSpriteAnimParams();
extern void SetEntryAnimation();
extern void DrawOrientedText();
extern void FormatTwoLineText();
extern void LoadMenuScreenResource();
extern void LoadKeyboardTilemap();
extern void ApplyLayerScrollAndClip();
extern void DrawOffsetText();
extern void SetEntryPointFromTableA();
extern void GetTextControlPos220();
extern void SetDefaultTextPosition();
extern void SetBackgroundTileRegion();
extern void DrawSpriteLabelText();
extern void RestartSpriteAnimation();
extern void target_020431e0();
extern void target_02043b68();
extern void ResetTextCursorRow();
extern void InitWidgetGroupCanvas();
extern void SelectMessageEntry();
extern void UpdateMessageScrollPosition();
extern void FlushPendingStreamIfNeeded();
extern void ScrollMessagePanel();
extern void MovePanelObjectByOffset();
extern void UploadSpriteFrame();
extern void FillScenePanelCanvasRows();
extern void ComputeMessageScrollPosition();
extern void ClearTextRowBuffer();
extern void DrawTextDefaultFont();
extern void NNS_G2dCharCanvasInitForOBJ1D();
extern void MemFill32();
extern void MemCopy32();
extern void ConstructArrayElements();


void LayoutMenuPanelBackground(void *a1)
{
  int v2;
  int i;
  int j;
  int k;
  int m;
  int v7;
  int v8;
  int v9;
  int v10;
  *(((u8 *) a1) + 454) = 1;
  v2 = *(((u32 *) a1) + 136);
  if (v2 != 0)
  {
    SetDefaultTextPosition(a1, v2);
  }
  RestartSpriteAnimation((int) a1, *(((u32 *) a1) + 137), 0);
  RestartSpriteAnimation((int) a1, *(((u32 *) a1) + 138), 0);
  RestartSpriteAnimation((int) a1, *(((u32 *) a1) + 139), 0);
  RestartSpriteAnimation((int) a1, *(((u32 *) a1) + 140), 0);
  for (i = 0; i < 15; ++i)
  {
    RestartSpriteAnimation((int) a1, *((((u32 *) a1) + i) + 141), 0);
  }

  for (j = 0; j < 6; ++j)
  {
    RestartSpriteAnimation((int) a1, *((((u32 *) a1) + j) + 156), 0);
  }

  for (k = 0; k < 3; ++k)
  {
    RestartSpriteAnimation((int) a1, *((((u32 *) a1) + k) + 162), 0);
  }

  for (m = 0; m < 6; ++m)
  {
    v7 = *((((u32 *) a1) + m) + 165);
    if (v7 != 0)
    {
      UpdateAnimationTimer((void *) (v7 + 36));
      StartWidgetMotion((void *) (v7 + 36), 0, -1, 0, 0, 0, 1u);
    }
  }

  v8 = *(((u32 *) a1) + 171);
  if (v8 != 0)
  {
    UpdateAnimationTimer((void *) (v8 + 36));
    StartWidgetMotion((void *) (v8 + 36), 0, -1, 0, 0, 0, 1u);
  }
  v9 = GetSpriteShapeSizeIndex(*(((u32 *) a1) + 54));
  LoadPaletteData(((int) ((void *) target_021a0a6c)) + (12 * v9), 160, *(((u32 *) a1) + 56), 32 * ((*(((u32 *) a1) + 114)) + 9), 32);
  v10 = GetBackgroundLayerIndex(*(((u32 *) a1) + 54));
  v10 = 20 * v10;
  FillTilemapRange(((char *) ((void *) target_021a0ad0)) + v10, 0);
  CopyTilemapRectangle(((char *) ((void *) target_021a0ad0)) + v10, 0, 0, 0x18u, 0x10u, ((char *) a1) + 412, 0, 0);
  FillTileRectRange(((char *) ((void *) target_021a0ad0)) + v10, 0, 0, 24, 16, 5);
  FillBackgroundLayerTiles((int) a1);
  *(((u16 *) a1) + 10) = 62;
  *(((u16 *) a1) + 11) = 27;
}



