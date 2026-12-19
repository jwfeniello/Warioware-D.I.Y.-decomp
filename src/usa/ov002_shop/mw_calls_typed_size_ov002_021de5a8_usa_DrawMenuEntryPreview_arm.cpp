/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawStagePlate ov002_021de5a8_usa_DrawMenuEntryPreview
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define str_ShopBStage_NCLR target_021f2404
#define IsValidSlotIndex target_021de4e0
#define GetPaletteIndexForTarget target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define LoadPaletteData target_02007a08
#define LoadPaletteFileToBuffer target_02007a6c
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define SetTilemapRectPalette target_02009578
#define MapCasePicture target_020429c0
#define MapCaseTitle target_020429ec
#define DrawAlignedSpriteLabel target_02041598
#define SetEntryAnimation target_02011960
#define DrawCaseTitleImage target_02041740
#define UploadSpriteTilesToVram target_020087c8
#define GetCasePictureOffset target_02042ad0
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* DrawStagePlate_data_021ed4c4: the palette row of each stage's picture. */
struct StagePalettes {
  int index[SHOP_STAGES];
};
/* Kinds of stage plate: the plate's kind sprite shows this animation. */
enum StageKind {
  STAGE_KIND_ROWS = 0,    /* stages 9-17 */
  STAGE_KIND_FIRST = 1,   /* stages 0-8 */
  STAGE_KIND_LAST = 2     /* stages 18-21 */
};
extern "C" {
extern const StagePalettes target_021ed4c4;
extern u8 str_ShopBStage_NCLR[], /* "ShopBStage.NCLR" */
    gMessageBank[];
int IsValidSlotIndex(int), GetPaletteIndexForTarget(int), GetBackgroundLayerIndex(int);
void LoadPaletteData(PaletteBuffer *, int, unsigned short *, int, int),
    LoadPaletteFileToBuffer(PaletteBuffer *, u8 *, int, int, int), FillTilemapRange(BgLayer *, int),
    CopyTilemapRectangle(BgLayer *, int, int, int, int, BgLayer *, int, int),
    SetTilemapRectPalette(BgLayer *, int, int, int, int, int),
    MapCasePicture(ShopStagePlate *, int, int, int, int, int),
    MapCaseTitle(ShopStagePlate *, int, int, int, int, int),
    DrawAlignedSpriteLabel(ShopStagePlate *, u8 *, u8 *, int, int, int, int, int, int, int),
    SetEntryAnimation(u8 *, int, int),
    DrawCaseTitleImage(ShopStagePlate *, u8 *, int, int, int, int, int, int, int),
    UploadSpriteTilesToVram(int, u8 *, u8 *, int, int);
u8 *GetMessageString(u8 *, int), *GetCasePictureOffset(ShopStagePlate *);
}

/* Shows `stage` on the stage plate: loads the plate's palette and the
 * stage's palette row into the sub screen's BG palette (VRAM target 36 =
 * GRAPHICS_SUB_ENGINE | GRAPHICS_BG), copies the plate's 23 x 15-tile
 * frame to its BG, draws the stage's name (message 0x60016 + stage) on the label and its text
 * (message 0x50046 + stage), sets the kind sprite and uploads the stage's
 * picture. */
extern "C" void DrawStagePlate(ShopStagePlate *plate, int stage) {
  StagePalettes list = target_021ed4c4;
  int row = list.index[stage];
  int kind;
  int rowStage = (stage >= SHOP_STAGE_ROWS_FIRST && stage <= SHOP_STAGE_SPECIAL_LAST);
  if (rowStage)
    kind = STAGE_KIND_ROWS;
  else if (IsValidSlotIndex(stage))
    kind = STAGE_KIND_FIRST;
  else
    kind = STAGE_KIND_LAST;
  int paletteIndex = GetPaletteIndexForTarget(36);
  PaletteBuffer *palette = &gPalettes[paletteIndex];
  LoadPaletteData(palette, 160, plate->palette.colors, 0, 32);
  LoadPaletteFileToBuffer(palette, str_ShopBStage_NCLR, 224, row << 5, 32);
  int layerIndex = GetBackgroundLayerIndex(plate->base.target);
  BgLayer *layer = &gBgLayers[layerIndex];
  FillTilemapRange(layer, 0);
  CopyTilemapRectangle(layer, 0, 0, 23, 15, &plate->base.tilemap, 0, 0);
  SetTilemapRectPalette(layer, 0, 0, 23, 15, 7);
  MapCasePicture(plate, 32, 16, 19, 9, 7);
  MapCaseTitle(plate, 12, 89, 21, 3, 5);
  if ((u8 *)plate->base.label)
    DrawAlignedSpriteLabel(plate, (u8 *)plate->base.label,
                    GetMessageString(gMessageBank, stage + 0x60016), 20, 2,
                    14, 0, 0, 0, 0);
  if ((u8 *)plate->base.kindSprite)
    SetEntryAnimation((u8 *)plate->base.kindSprite, kind, 0);
  DrawCaseTitleImage(plate, GetMessageString(gMessageBank, stage + 0x50046), 12, 89,
                  21, 3, 2, 80, 1041);
  u8 *pictures = plate->stageImages.pixels;
  int target = plate->base.target;
  UploadSpriteTilesToVram(target, pictures + stage * SHOP_STAGE_IMAGE_BYTES, GetCasePictureOffset(plate),
                          SHOP_STAGE_IMAGE_BYTES, 0);
}
