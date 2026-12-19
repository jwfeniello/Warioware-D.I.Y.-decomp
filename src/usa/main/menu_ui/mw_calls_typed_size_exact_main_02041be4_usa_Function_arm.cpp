/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutCaseFront main_02041be4_usa_Function
#define CopyTilemapRectangle target_0200906c
#define RestartCaseSpriteAnimation target_02042e00
#define LoadPaletteData target_02007a08
#define GetBackgroundLayerIndex target_02009c9c
#define ClearMotion target_0200d814
#define PushMotionKeyframe target_0200d78c
#define LayoutCaseFront_data_020b8030 target_020b8030
#define PlaceCaseTitle target_02042420
#define GetPaletteIndexForTarget target_02007eb0
#define FillTilemapRange target_02008e20
#define SetTilemapRectPalette target_02009578
#define FillTilemapSequence target_02009770
#define MapCaseImage target_02042a60
#define PlaceCase target_020423c8
#define gBgLayers target_021a0ad0
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* Stops a sprite's motion and puts it back at its start. */
#define RESET_ANIM(p)                                     \
  do {                                                    \
    MenuSprite *q_ = (p);                                 \
    if (q_ != 0) {                                        \
      ClearMotion(q_->motion);                   \
      PushMotionKeyframe(q_->motion, 0, -1, 0, 0, 0, 1);   \
    }                                                     \
  } while (0)

/* Tilemap rows of one design in CreationCase.tilemap. */
#define CASE_DESIGN_ROWS 0x12

extern "C" {
/* Per kind: the fill colour of the text and its x and y. */
extern const u8 LayoutCaseFront_data_020b8030[];
extern const s16 target_020b805c[];
extern const s16 target_020b8086[];
void PlaceCaseTitle(CreationCase *, MenuSprite *);
void ClearMotion(void *);
void PushMotionKeyframe(void *, int, int, int, int, int, int);
void RestartCaseSpriteAnimation(CreationCase *, MenuSprite *, int);
int GetPaletteIndexForTarget(s32);
void LoadPaletteData(void *, int, s32, int, int);
int GetBackgroundLayerIndex(s32);
void FillTilemapRange(void *, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void SetTilemapRectPalette(void *, int, int, int, int, int);
void FillTilemapSequence(void *, int, int, int, int, int);
void MapCaseImage(void *, int, int, int, int, int, int);
void PlaceCase(void *);

/* Draws the case's package layout (view 0): places caseTitle, resets
 * the package sprites' motions and restarts the second layout's sprites
 * (RestartCaseSpriteAnimation, probably to hide them), loads the colour's 16
 * colours and the accent colour's 4 into BG palette 5, and draws the
 * package tilemap (24 x 18 tiles) by kind: a game case by whether the
 * design is special (rows 2-3, or 0-1 while unknown1C5), a record sleeve by
 * design with its 4 x 4 sticker at (10, 7), a comic cover with its 6 x 6
 * sticker at (9, 6). Then the text area and the case's position. */
void LayoutCaseFront(CreationCase *box) {
  int i, j, k;
  box->view = 0;
  if (box->caseTitle != 0)
    PlaceCaseTitle(box, box->caseTitle);
  RESET_ANIM(box->caseAuthor);
  RESET_ANIM(box->sprite228);
  RESET_ANIM(box->caseBrand);
  RESET_ANIM(box->caseOriginLabel);
  for (i = 0; i < 15; i++)
    RESET_ANIM(box->sprites234[i]);
  for (j = 0; j < 6; j++)
    RESET_ANIM(box->caseDateDigits[j]);
  for (k = 0; k < 3; k++)
    RESET_ANIM(box->lengthDigits[k]);
  for (i = 0; i < CASE_BACK_SPRITES; i++)
    RestartCaseSpriteAnimation(box, box->caseBackDateDigits[i], 0);
  RestartCaseSpriteAnimation(box, box->backSprite2AC, 0);

  u8 *palette = (u8 *)gPalettes + GetPaletteIndexForTarget(box->layer) * sizeof(PaletteBuffer);
  LoadPaletteData(palette, 0xa0, (s32)box->palette.colors, box->color << 5, 0x20);
  LoadPaletteData(palette, 0xb8, (s32)box->palette.colors, (box->accentColor << 5) + 0x18, 8);

  u8 *tilemap = (u8 *)gBgLayers + GetBackgroundLayerIndex(box->layer) * sizeof(BgLayer);
  FillTilemapRange(tilemap, 0);
  switch (box->kind) {
  case 0: {
    int base = box->unknown1C5 != 0 ? 0 : 2;
    CopyTilemapRectangle(tilemap, 0, 0, 0x18, 0x12, &box->tilemap, 0, (base + ((u32)box->design >> 3)) * CASE_DESIGN_ROWS);
    break;
  }
  case 1:
    CopyTilemapRectangle(tilemap, 0, 0, 0x18, 0x12, &box->tilemap, 0, box->design * CASE_DESIGN_ROWS);
    CopyTilemapRectangle(tilemap, 10, 7, 4, 4, &box->tilemap, 0x18, box->sticker << 2);
    break;
  case 2:
    CopyTilemapRectangle(tilemap, 0, 0, 0x18, 0x12, &box->tilemap, 0, 0);
    CopyTilemapRectangle(tilemap, 9, 6, 6, 6, &box->tilemap, 0x18, box->sticker * 6);
    break;
  }
  SetTilemapRectPalette(tilemap, 0, 0, 0x18, 0x12, 5);
  if (box->unknown1C5 != 0)
    FillTilemapSequence((u8 *)gBgLayers + GetBackgroundLayerIndex(box->layer) * sizeof(BgLayer), 10, 4, 0x2a0, 0xc, 8);
  s32 kind = box->kind;
  MapCaseImage(box, target_020b805c[kind], target_020b8086[kind], 0x10, 3, LayoutCaseFront_data_020b8030[kind], 0x3c0);
  PlaceCase(box);
}
}
