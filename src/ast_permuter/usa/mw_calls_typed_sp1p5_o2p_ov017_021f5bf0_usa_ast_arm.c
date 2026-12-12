/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUseLoadedGraphicsRecord ov017_021f5bf0_usa_ast
#define UpdateGraphicsMenuObjects target_021f3ae8
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define GetGraphicsEditTargetData target_021f5ec8
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define CopySurfacePixelRegion target_01ff84c8
#define ReadPackedTileRegion target_01ff8ab0
#define WritePackedTileRegion target_01ff8bc4
#define ExtractSurfacePixelMask target_01ff8d74
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ResetMenuSoundState target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define FreeEditorBuffers target_020167d0
#define HideEditorPanelWithMotion target_02039864
#define PlayGraphicsEditorChangeSound target_021f3434
#define WriteCanvasToEditTarget target_021f51f4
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
M2C_UNK * CopyCanvasLayerBuffer(M2C_UNK *, void *);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02200a6a;
extern M2C_UNK target_02200a6c;
extern M2C_UNK target_02200d2a;
extern M2C_UNK target_02200d2c;
extern M2C_UNK target_02202600;
extern s16 target_021a2b78;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021cb850;
extern u32 target_021a2c94;
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 GetGraphicsEditTargetData(u32, u32, s32);
u16 GetObjectFrameTileCount(s32, s32);
u16 GetFreeObjectTileCount(s32);
void * DestructImageBuffer(void *);
void ConstructImageBuffer(void *);
void InitCanvasSurface(void *, s32, u32);
void CopySurfacePixelRegion(void *, s32, s32, u32, u32, void *, s32, s32);
void ReadPackedTileRegion(void *, u8 *);
void WritePackedTileRegion(void *, u8 *);
void ExtractSurfacePixelMask(void *, s8 *, s32);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetAnimationIfChanged(void *, s32);
void SetWidgetPosition(void *, s16, s16);
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void FreeEditorBuffers(void *);
void GetSpriteTileOffsetForEngine(void *);
void HideEditorPanelWithMotion(void *);
void PlayGraphicsEditorChangeSound(void *);
void UpdateGraphicsMenuObjects(void *, s32);
void WriteCanvasToEditTarget(void *);


void SetUseLoadedGraphicsRecord(void *arg0, u8 arg1)
{
  s32 var_r5;
  *((u8 *) (((u8 *) arg0) + 0x1CDA8)) = (*((u8 *) (((u8 *) arg0) + 0x23E54)) = arg1);
  if ((*((u8 *) (((u8 *) arg0) + 0x23E54))) != 0)
  {
    var_r5 = 0;
    do
    {
      CopyCanvasLayerBuffer((arg0 + 0x1D440) + (var_r5 << 7), (arg0 + 0x1D940) + (var_r5 << 7));
      GetSpriteTileOffsetForEngine((void *) ((var_r5 * 0xC) + ((s32) (arg0 + 0x1CE04))));
      var_r5 += 1;
    }
    while (var_r5 < 4);
    *((M2C_UNK **) (((u8 *) (&target_021cad24)) + 0xB2C)) = (M2C_UNK *) (*((M2C_UNK **) (((u8 *) arg0) + 0x23E58)));
    UpdateGraphicsMenuObjects(arg0, 0);
    return;
  }
  *((M2C_UNK **) (((u8 *) (&target_021cad24)) + 0xB2C)) = &target_021b5d24;
  UpdateGraphicsMenuObjects(arg0, 0);
}



