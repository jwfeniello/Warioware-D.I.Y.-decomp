/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEntryTextValue main_02042d58_usa_ast
#define GetEntryTextChar target_0202a6a0
#define ConstructResource target_0200794c
#define ConstructWidget_0200dc94 target_0200dc94
#define DestructWidgetList_02011b80 target_02011b80
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetTilemapCell target_0200967c
#define GetBackgroundLayerIndex target_02009c9c
#define GetSpriteTileNumber target_0200aa84
#define GetTextMaxLineWidth target_0200b738
#define LinearInterpolate target_0200c4b8
#define _s32_div_f target_020b3f68
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define ExpandTextMarkers target_0200c084
#define GetRecordBarChartValue target_02042d84
#define MeasureMessageWidth target_02042fa0
#define DestructImageBuffer target_01ff81fc
#define InitSoundHandle target_02005b54
#define DestructImageBufferC target_02008c44
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ResetMessageScrollState target_02045c94
#define ConstructImageBuffer target_01ff81c4
#define ReleaseImageBuffer target_01ff8364
#define CopyTilesWithDefault target_01ff87cc
#define OperatorDelete_02002878 target_02002878
#define ConstructPaletteResource target_02007930
#define FreeDynamicBuffer target_020079c0
#define LoadPaletteData target_02007a08
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
#define SetTilemapCell target_020094f0
#define FillTileRectRange target_02009578
#define FillTilemapSequence target_02009770
#define InitTextStringBuffer target_0200c034
#define SetMessageArg target_0200c250
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define PushWidgetKeyframes target_0200d91c
#define PushScenePanelKeyframes target_0200da28
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimParams target_020118bc
#define DrawOrientedText target_020175e4
#define SetRect_0203734c target_0203734c
#define SetEntryPointFromTableA target_020423c8
#define SetDefaultTextPosition target_02042454
#define FillBackgroundLayerTiles target_02042a18
#define DrawSpriteLabelText target_02042c28
#define RestartSpriteAnimation target_02042e00
#define InitWidgetGroupCanvas target_0204436c
#define UpdateMessageScrollPosition target_02044bfc
#define FlushPendingStreamIfNeeded target_02044db0
#define UploadSpriteFrame target_02045a08
#define FillScenePanelCanvasRows target_02045a5c
#define ComputeMessageScrollPosition target_02045c58
#define ClearTextRowBuffer target_0204645c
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
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int ** ConstructResource();
extern int ** ConstructWidget_0200dc94();
extern int ** DestructWidgetList_02011b80();
extern int GetSpriteShapeSizeIndex();
extern int GetTilemapCell();
extern int GetBackgroundLayerIndex();
extern int GetSpriteTileNumber();
extern int GetTextMaxLineWidth();
extern int LinearInterpolate();
extern int _s32_div_f();
extern short GetAbsoluteX();
extern short GetAbsoluteY();
extern signed char * ExpandTextMarkers();
extern unsigned int GetRecordBarChartValue();
extern unsigned int MeasureMessageWidth();
extern unsigned short GetEntryTextChar();
extern void * DestructImageBuffer();
extern void * InitSoundHandle();
extern void * DestructImageBufferC();
extern void * ConstructMenuControlBase();
extern void * ConstructMenuControlBaseB();
extern void * ConstructWidgetList_02011758();
extern void * ResetMessageScrollState();
extern void ConstructImageBuffer();
extern void ReleaseImageBuffer();
extern void CopyTilesWithDefault();
extern void OperatorDelete_02002878();
extern void ConstructPaletteResource();
extern void FreeDynamicBuffer();
extern void LoadPaletteData();
extern void ConstructSceneControlBase();
extern void ReleaseTileBuffer();
extern void FillTilemapRange();
extern void FillTileRect_02008ec0();
extern void CopyTilemapRectangle();
extern void SetTilemapCell();
extern void FillTileRectRange();
extern void FillTilemapSequence();
extern void InitTextStringBuffer();
extern void SetMessageArg();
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
extern void DrawOrientedText();
extern void SetRect_0203734c();
extern void SetEntryPointFromTableA();
extern void SetDefaultTextPosition();
extern void FillBackgroundLayerTiles();
extern void DrawSpriteLabelText();
extern void RestartSpriteAnimation();
extern void InitWidgetGroupCanvas();
extern void UpdateMessageScrollPosition();
extern void FlushPendingStreamIfNeeded();
extern void UploadSpriteFrame();
extern void FillScenePanelCanvasRows();
extern void ComputeMessageScrollPosition();
extern void ClearTextRowBuffer();
extern void NNS_G2dCharCanvasInitForOBJ1D();
extern void MemFill32();
extern void MemCopy32();
extern void ConstructArrayElements();


unsigned short GetEntryTextValue(void *a1, void *a2, int *a3, int a4)
{
  u32 new_var;
  if ((*(((u32 *) a1) + 115)) == 1)
  {
    new_var = *(((u32 *) a1) + 114);
    return GetEntryTextChar(a3, new_var, a4);
  }
  else
  {
    return *(((u16 *) a2) + 86);
  }
}



