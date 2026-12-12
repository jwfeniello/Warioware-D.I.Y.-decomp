/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGraphicsEditorBrushPanel_021f33b0 ov017_021f33b0_usa_ast
#define IsSceneModeInRange3To5 target_021e3080
#define GetBrushSizeIndex target_021f5e64
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define CopyCanvasLayerBuffer target_02012c1c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define GetCanvasPixel target_01ff8a38
#define GetTiledPixelAddress_0200811c target_0200811c
#define GetSpriteTileNumber target_0200aa84
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define CheckGraphicsToolRestriction target_021f5f7c
#define GetMessageString target_0200c3cc
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define GetFrameData target_021f1290
#define DestructImageBuffer target_01ff81fc
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define FillBufferRange target_01ff8398
#define CopyClampedBufferRange target_01ff8488
#define CopyTilesWithDefault target_01ff87cc
#define SetCanvasPixel target_01ff89bc
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define FreeEditorBuffers target_020167d0
#define GetSpriteTileOffsetForEngine target_020168f8
#define CommitSaveWithWorkerSync target_0202c25c
#define WriteChecksummedSaveBlock target_0202c45c
#define HideEditorPanelWithMotion target_02039864
#define PlayGraphicsEditorChangeSound target_021f3434
#define UpdateGraphicsMenuObjects target_021f3ae8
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
extern M2C_UNK * CopyCanvasLayerBuffer();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 GetCanvasPixel();
extern s32 GetTiledPixelAddress_0200811c();
extern s32 GetSpriteTileNumber();
extern s32 GetObjectAnimationByte15();
extern s32 GetObjectAnimationByte16();
extern s32 IsSceneModeInRange3To5();
extern s32 GetBrushSizeIndex();
extern s32 CheckGraphicsToolRestriction();
extern s8 * GetMessageString();
extern u16 NNS_G2dFontFindGlyphIndex();
extern u8 * GetFrameData();
extern u8 target_021a0ae4[];
extern u8 target_021a2760[];
extern u8 target_021a2bcc[];
extern u8 target_021a2c24[];
extern u8 target_021a2c88[];
extern u8 target_021a2c8c[];
extern u8 target_021a2c94[];
extern u8 target_021a2d24[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021ff914[];
extern u8 target_02202600[];
extern u8 target_02202c10[];
extern u8 target_02202c44[];
extern u8 target_022052c4[];
extern void * DestructImageBuffer();
extern void * NNS_G2dFontGetCharWidthsFromIndex();
extern void ConstructImageBuffer();
extern void InitCanvasSurface();
extern void ReleaseImageBuffer();
extern void FillBufferRange();
extern void CopyClampedBufferRange();
extern void CopyTilesWithDefault();
extern void SetCanvasPixel();
extern void LoadTwoResources();
extern void PlaySoundEffect();
extern void StopSoundHandle_02005be0();
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void SetSpriteAnimationIndex();
extern void SetAnimationIfChanged();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SetControlPositionAndRefresh();
extern void MoveWidgetToAbsolutePositionAlt();
extern void SetEntryAnimation();
extern void FreeEditorBuffers();
extern void GetSpriteTileOffsetForEngine();
extern void CommitSaveWithWorkerSync();
extern void WriteChecksummedSaveBlock();
extern void HideEditorPanelWithMotion();
extern void PlayGraphicsEditorChangeSound();
extern void UpdateGraphicsMenuObjects();


void DrawGraphicsEditorBrushPanel_021f33b0(void *arg0)
{
  int iVar1;
  u32 new_var;
  LoadTwoResources((int *) ((u32) target_022052c4));
  if (((*((u8 *) (((int) arg0) + 0x1cd9c))) == '\0') && ((iVar1 = IsSceneModeInRange3To5(arg0), iVar1 != 0)))
  {
    return;
  }
  new_var = (u32) target_021a0ae4;
  if ((*((u8 *) (((int) arg0) + 0x1cda5))) == '\0')
  {
    FillTilemapRange((void *) ((u32) target_021a0ae4), 0);
    return;
  }
  iVar1 = GetBrushSizeIndex(arg0);
  LoadScreenTilemap((void *) new_var, *((int **) ((iVar1 * 4) + ((u32) target_02202c10))), 0, 0);
  return;
}



