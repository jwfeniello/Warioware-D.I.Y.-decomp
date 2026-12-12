/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutTextControlTilemap main_02041be4_usa_Function
#define CopyTilemapRectangle target_0200906c
#define gBgLayers target_021a0ad0
#define RestartSpriteAnimation target_02042e00
#define LoadPaletteData target_02007a08
#define GetBackgroundLayerIndex target_02009c9c
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotion target_0200d78c
#define gPalettes target_021a0a6c
#define GetTextControlPos220 target_02042420
#define GetSpriteShapeSizeIndex target_02007eb0
#define FillTilemapRange target_02008e20
#define SetTilemapRectPalette target_02009578
#define FillTilemapSequence target_02009770
#define SetBackgroundTileRegion target_02042a60
#define SetEntryPointFromTableA target_020423c8
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

#define RESET_ANIM(p)                                     \
  do {                                                    \
    u8 *q_ = (p);                                         \
    if (q_ != 0) {                                        \
      UpdateAnimationTimer(q_ + 0x24);                         \
      StartWidgetMotion(q_ + 0x24, 0, -1, 0, 0, 0, 1);      \
    }                                                     \
  } while (0)

extern "C" {
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern const u8 target_020b8030[];
extern const s16 target_020b805c[];
extern const s16 target_020b8086[];
void GetTextControlPos220(void *, void *);
void UpdateAnimationTimer(void *);
void StartWidgetMotion(void *, int, int, int, int, int, int);
void RestartSpriteAnimation(void *, s32, int);
int GetSpriteShapeSizeIndex(s32);
void LoadPaletteData(void *, int, s32, int, int);
int GetBackgroundLayerIndex(s32);
void FillTilemapRange(void *, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void SetTilemapRectPalette(void *, int, int, int, int, int);
void FillTilemapSequence(void *, int, int, int, int, int);
void SetBackgroundTileRegion(void *, int, int, int, int, int, int);
void SetEntryPointFromTableA(void *);

void LayoutTextControlTilemap(u8 *obj) {
  int i, j, k;
  U8(obj, 0x1c6) = 0;
  if (PTR(obj, 0x220) != 0)
    GetTextControlPos220(obj, PTR(obj, 0x220));
  RESET_ANIM(PTR(obj, 0x224));
  RESET_ANIM(PTR(obj, 0x228));
  RESET_ANIM(PTR(obj, 0x22c));
  RESET_ANIM(PTR(obj, 0x230));
  for (i = 0; i < 15; i++)
    RESET_ANIM(PTR(obj + i * 4, 0x234));
  for (j = 0; j < 6; j++)
    RESET_ANIM(PTR(obj + j * 4, 0x270));
  for (k = 0; k < 3; k++)
    RESET_ANIM(PTR(obj + k * 4, 0x288));
  for (i = 0; i < 6; i++)
    RestartSpriteAnimation(obj, S32(obj + i * 4, 0x294), 0);
  RestartSpriteAnimation(obj, S32(obj, 0x2ac), 0);

  u8 *bg = gPalettes + GetSpriteShapeSizeIndex(S32(obj, 0xd8)) * 0xc;
  LoadPaletteData(bg, 0xa0, S32(obj, 0xe0), U8(obj, 0x1d0) << 5, 0x20);
  LoadPaletteData(bg, 0xb8, S32(obj, 0xe0), (U8(obj, 0x1d1) << 5) + 0x18, 8);

  u8 *tm = gBgLayers + GetBackgroundLayerIndex(S32(obj, 0xd8)) * 0x14;
  FillTilemapRange(tm, 0);
  switch (S32(obj, 0x1c8)) {
  case 0: {
    int base = U8(obj, 0x1c5) != 0 ? 0 : 2;
    CopyTilemapRectangle(tm, 0, 0, 0x18, 0x12, obj + 0x188, 0, (base + ((u32)U8(obj, 0x1d2) >> 3)) * 0x12);
    break;
  }
  case 1:
    CopyTilemapRectangle(tm, 0, 0, 0x18, 0x12, obj + 0x188, 0, U8(obj, 0x1d2) * 0x12);
    CopyTilemapRectangle(tm, 10, 7, 4, 4, obj + 0x188, 0x18, U8(obj, 0x1d3) << 2);
    break;
  case 2:
    CopyTilemapRectangle(tm, 0, 0, 0x18, 0x12, obj + 0x188, 0, 0);
    CopyTilemapRectangle(tm, 9, 6, 6, 6, obj + 0x188, 0x18, U8(obj, 0x1d3) * 6);
    break;
  }
  SetTilemapRectPalette(tm, 0, 0, 0x18, 0x12, 5);
  if (U8(obj, 0x1c5) != 0)
    FillTilemapSequence(gBgLayers + GetBackgroundLayerIndex(S32(obj, 0xd8)) * 0x14, 10, 4, 0x2a0, 0xc, 8);
  s32 m = S32(obj, 0x1c8);
  SetBackgroundTileRegion(obj, target_020b805c[m], target_020b8086[m], 0x10, 3, target_020b8030[m], 0x3c0);
  SetEntryPointFromTableA(obj);
}
}
