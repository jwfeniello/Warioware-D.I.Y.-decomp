/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutCaseBack main_02042078_usa_ast
#define RestartSpriteAnimation target_02042e00
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define gBgLayers target_021a0ad0
#define LoadPaletteData target_02007a08
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define FillBackgroundLayerTiles target_02042a18
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define SetTilemapRectPalette target_02009578
#define SetDefaultTextPosition target_02042454
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int LoadPaletteData();
extern int GetSpriteShapeSizeIndex();
extern int GetBackgroundLayerIndex();
extern int FillBackgroundLayerTiles();
extern void FillTilemapRange();
extern void CopyTilemapRectangle();
extern void SetTilemapRectPalette();
extern void StartWidgetMotion();
extern void UpdateAnimationTimer();
extern void SetDefaultTextPosition();
extern void RestartSpriteAnimation();

/* Draws the case's second layout (view 1): places sprite220, restarts
 * the package sprites (RestartSpriteAnimation, probably to hide them),
 * resets the second layout's sprites' motions, loads colour set kind + 9
 * into BG palette 5, draws the second tilemap (24 x 16 tiles) and moves
 * the case to (62, 27). */
void LayoutCaseBack(CreationCase *box)
{
  MenuSprite *sprite220;
  int i;
  int j;
  int k;
  int m;
  MenuSprite *sprite;
  MenuSprite *last;
  int palette;
  int tilemap;
  box->view = 1;
  sprite220 = box->sprite220;
  if (sprite220 != 0)
  {
    SetDefaultTextPosition(box, sprite220);
  }
  RestartSpriteAnimation((int) box, box->titleLabel, 0);
  RestartSpriteAnimation((int) box, box->sprite228, 0);
  RestartSpriteAnimation((int) box, box->sprite22C, 0);
  RestartSpriteAnimation((int) box, box->sprite230, 0);
  for (i = 0; i < 15; ++i)
  {
    RestartSpriteAnimation((int) box, box->sprites234[i], 0);
  }

  for (j = 0; j < 6; ++j)
  {
    RestartSpriteAnimation((int) box, box->letterSprites[j], 0);
  }

  for (k = 0; k < 3; ++k)
  {
    RestartSpriteAnimation((int) box, box->lengthDigits[k], 0);
  }

  for (m = 0; m < CASE_BACK_SPRITES; ++m)
  {
    sprite = box->backSprites[m];
    if (sprite != 0)
    {
      UpdateAnimationTimer(sprite->motion);
      StartWidgetMotion(sprite->motion, 0, -1, 0, 0, 0, 1u);
    }
  }

  last = box->backSprite2AC;
  if (last != 0)
  {
    UpdateAnimationTimer(last->motion);
    StartWidgetMotion(last->motion, 0, -1, 0, 0, 0, 1u);
  }
  palette = GetSpriteShapeSizeIndex(box->layer);
  LoadPaletteData(((int) ((void *) gPalettes)) + (sizeof(PaletteBuffer) * palette), 160, box->palette.colors, 32 * (box->kind + 9), 32);
  tilemap = GetBackgroundLayerIndex(box->layer);
  tilemap = 20 * tilemap; /* sizeof(BgLayer); the unsigned sizeof compiles differently */
  FillTilemapRange(((char *) ((void *) gBgLayers)) + tilemap, 0);
  CopyTilemapRectangle(((char *) ((void *) gBgLayers)) + tilemap, 0, 0, 0x18u, 0x10u, &box->tilemap19C, 0, 0);
  SetTilemapRectPalette(((char *) ((void *) gBgLayers)) + tilemap, 0, 0, 24, 16, 5);
  FillBackgroundLayerTiles((int) box);
  box->list.x = 62;
  box->list.y = 27;
}
