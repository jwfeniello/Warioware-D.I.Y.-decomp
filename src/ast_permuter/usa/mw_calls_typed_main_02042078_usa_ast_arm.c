/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutMenuPanelBackground main_02042078_usa_ast
#define RestartSpriteAnimation target_02042e00
#define gBgLayers target_021a0ad0
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define LoadPaletteData target_02007a08
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define FillBackgroundLayerTiles target_02042a18
#define gPalettes target_021a0a6c
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define SetTilemapRectPalette target_02009578
#define SetDefaultTextPosition target_02042454
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int LoadPaletteData();
extern int GetSpriteShapeSizeIndex();
extern int GetBackgroundLayerIndex();
extern int FillBackgroundLayerTiles();
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern void FillTilemapRange();
extern void CopyTilemapRectangle();
extern void SetTilemapRectPalette();
extern void StartWidgetMotion();
extern void UpdateAnimationTimer();
extern void SetDefaultTextPosition();
extern void RestartSpriteAnimation();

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
  LoadPaletteData(((int) ((void *) gPalettes)) + (12 * v9), 160, *(((u32 *) a1) + 56), 32 * ((*(((u32 *) a1) + 114)) + 9), 32);
  v10 = GetBackgroundLayerIndex(*(((u32 *) a1) + 54));
  v10 = 20 * v10;
  FillTilemapRange(((char *) ((void *) gBgLayers)) + v10, 0);
  CopyTilemapRectangle(((char *) ((void *) gBgLayers)) + v10, 0, 0, 0x18u, 0x10u, ((char *) a1) + 412, 0, 0);
  SetTilemapRectPalette(((char *) ((void *) gBgLayers)) + v10, 0, 0, 24, 16, 5);
  FillBackgroundLayerTiles((int) a1);
  *(((u16 *) a1) + 10) = 62;
  *(((u16 *) a1) + 11) = 27;
}

