/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectTileCostSummary ov017_021fc968_usa_local_context
#define DrawNumber target_02037970
#define GetFreeObjectTileCount target_0203135c
#define CopyTilemap target_02008fe0
#define GetSpriteTileNumber target_0200aa84
#define CreateObjectAnimation target_0202ed94
#define ClearGameObject target_02030328
#define ClearObjectAnimationEntry target_0203039c
#define IsObjectSlotUsed target_02030964
#define ObjectRulesReferenceValue target_02030b3c
#define FindObjectSlotIndex target_02030f50
#define ClearObjectNameEntry target_02030f94
#define GetObjectNameString target_02031018
#define GetObjectAnimationByte15 target_020310a4
#define CountObjectAnimations target_02031408
#define GetObjectAnimationByte16 target_02031458
#define IsMicrogameObjectNameTaken target_0203187c
#define IsObjectAnimationNameTaken target_020318e8
#define _s32_div_f target_020b3f68
#define IsGlobalMode2Or4_021ff77c target_021ff77c
#define GetMessageString target_0200c3cc
#define TransitionEditorMode target_02204984
#define GetObjectAnimationByte target_02030fec
#define SeekControlAnimationToEnd target_0200e360
#define GetObjectAnimationCapacity target_02031200
#define GetObjectFrameTileCount target_0203127c
#define SquarePlusOne16 target_02031868
#define DestructImageBuffer target_01ff81fc
#define DestructGraphicsEditorPanel_021f6b84 target_021f6b84
#define DeletingDestructGraphicsEditorPanel_021f6fd0 target_021f6fd0
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawGlyphWithDefault target_01ff8724
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define DrawTiledWindow target_0200910c
#define SetSpriteAnimationIndex target_0200aa2c
#define ResetAnimationIfActive target_0200e460
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define SetModeIfChanged target_020176c4
#define DrawObjectSlotIconToCanvas target_0202cce8
#define SetObjectEditorOption target_02030fd8
#define InitFramePreviewCanvas target_02035d60
#define DrawSpriteText_020375f0 target_020375f0
#define DrawSpriteText_020376c4 target_020376c4
#define DrawNumberAlt target_02037ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define ShowSelectionPromptMessage target_02038ab8
#define DrawEditorPromptBackground target_02038ca0
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define OpenTextInputEditorAlt target_0203b390
#define WriteEditedText_0203b55c target_0203b55c
#define SetScrollValueBottom_021fb984 target_021fb984
#define PopulateObjectAnimationSelector target_021fd148
#define RestoreFrameEditorPanel_021fd548 target_021fd548
#define ShowGraphicsFrameEditorPanel_021fd698 target_021fd698
#define UpdateEditorControlPair target_021fdc98
#define RenderResizedAnimationFrames target_021fdd2c
#define DrawObjectFrameTilePreview target_021fe128
#define DrawFrameSizePickerTilemap_021fe378 target_021fe378
#define SetGraphicsToolEnabled target_021fefa4
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define ShowObjectAnimationFrames target_021ff4e0
#define SetObjectAnimationControlsVisibility_021ff690 target_021ff690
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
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
#define __PAIR64__(hi, lo) (((u64)(u32)(hi) << 32) | (u32)(lo))
#define __SPAIR64__(hi, lo) ((s64)__PAIR64__(hi, lo))
#define __PAIR32__(hi, lo) (((u32)(u16)(hi) << 16) | (u16)(lo))
extern int GetSpriteTileNumber();
extern int CreateObjectAnimation();
extern int ClearGameObject();
extern int ClearObjectAnimationEntry();
extern int IsObjectSlotUsed();
extern int ObjectRulesReferenceValue();
extern int FindObjectSlotIndex();
extern int ClearObjectNameEntry();
extern int GetObjectNameString();
extern int GetObjectAnimationByte15();
extern int CountObjectAnimations();
extern int GetObjectAnimationByte16();
extern int IsMicrogameObjectNameTaken();
extern int IsObjectAnimationNameTaken();
extern int _s32_div_f();
extern int IsGlobalMode2Or4_021ff77c();
extern signed char *GetMessageString();
extern u8 target_020ca010[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0b20[];
extern u8 target_021a2760[];
extern u8 target_021a2ba0[];
extern u8 target_021a2ba4[];
extern u8 target_021a2c24[];
extern u8 target_021a2c64[];
extern u8 target_021a2c68[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_022010ac[];
extern u8 target_02202600[];
extern u8 target_0220328c[];
extern u8 target_02203544[];
extern u8 target_02203704[];
extern u8 target_02203944[];
extern u8 target_02203d04[];
extern u8 target_02204184[];
extern u8 TransitionEditorMode[];
extern u8 target_02205524[];
extern u8 target_02205be4[];
extern u8 target_02205da4[];
extern u8 target_02206024[];
extern u8 target_02206424[];
extern unsigned char GetObjectAnimationByte();
extern unsigned int SeekControlAnimationToEnd();
extern unsigned short GetObjectAnimationCapacity();
extern unsigned short GetObjectFrameTileCount();
extern unsigned short GetFreeObjectTileCount();
extern unsigned short SquarePlusOne16();
extern void *DestructImageBuffer();
extern void *DestructGraphicsEditorPanel_021f6b84();
extern void *DeletingDestructGraphicsEditorPanel_021f6fd0();
extern void ConstructImageBuffer();
extern void InitCanvasSurface();
extern void FillBufferRange();
extern void DrawGlyphWithDefault();
extern void PlaySoundEffect();
extern void ResetMenuSoundState();
extern void CopyTilemap();
extern void DrawTiledWindow();
extern void SetSpriteAnimationIndex();
extern void ResetAnimationIfActive();
extern void EnableButtonAndRefresh();
extern void CloseControlIfOpen();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetAnimationCallback();
extern void SetControlPositionAndRefresh();
extern void MoveControlToControl();
extern void MoveWidgetToAbsolutePositionAlt();
extern void RestartControlAnimation();
extern void SetEntryAnimation();
extern void ShowControlWithParams();
extern void GetSpriteTileOffsetForEngine();
extern void DrawTileGraphicToLayers();
extern void SetModeIfChanged();
extern void DrawObjectSlotIconToCanvas();
extern void SetObjectEditorOption();
extern void InitFramePreviewCanvas();
extern void DrawSpriteText_020375f0();
extern void DrawSpriteText_020376c4();
extern void DrawNumber();
extern void DrawNumberAlt();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptWindow_02038514();
extern void SizePromptToText();
extern void ShowSelectionPromptMessage();
extern void DrawEditorPromptBackground();
extern void ResetTextEditorState();
extern void OpenTextInputEditor();
extern void OpenTextInputEditorAlt();
extern void WriteEditedText_0203b55c();
extern void SetScrollValueBottom_021fb984();
extern void PopulateObjectAnimationSelector();
extern void RestoreFrameEditorPanel_021fd548();
extern void ShowGraphicsFrameEditorPanel_021fd698();
extern void UpdateEditorControlPair();
extern void RenderResizedAnimationFrames();
extern void DrawObjectFrameTilePreview();
extern void DrawFrameSizePickerTilemap_021fe378();
extern void SetGraphicsToolEnabled();
extern void SetObjectCapacitySprite_021ff348();
extern void ShowObjectAnimationFrames();
extern void SetObjectAnimationControlsVisibility_021ff690();

void DrawObjectTileCostSummary(void *a1, int a2, unsigned int a3) {
  int v6;
  int v7;
  int v8;
  char *v9;

  v6 = GetFreeObjectTileCount((*(u32 *)(target_021cad24 + 0xb2c)));
  v7 = v6;
  if (a2 != 0)
    v8 = v6 - a3;
  else
    v8 = v6 + a3;
  u8 *context = target_021a0ae4;
  if (a2 != 0)
    v9 = (char *)a1 + 9772;
  else
    v9 = (char *)a1 + 9792;
  CopyTilemap(((void *)context), 3, 5, v9);
  DrawNumber(((void *)context), 9, 7, v7, 3, 15);
  DrawNumber(((void *)context), 17, 7, a3, 3, 15);
  DrawNumber(((void *)context), 25, 7, v8, 4, 15);
}
