/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCachedRowLabel ov004_021de8ec_usa_DrawCachedRowLabel
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapSequence target_02009770
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define HandleTextColorModeTag target_0200b8a0
#define DrawOrientedTaggedText target_0200bf04
#define QueueCanvasToVram target_01ff87cc
#define gBgLayers target_021a0ad0
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/company.h"

extern "C" {
int GetBackgroundLayerIndex(int target);
void FillTilemapSequence(BgLayer *layer, int x, int y, unsigned short firstTile, int width, int height);
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *canvas, void *characters, int width, int height, int colorMode);
void NNS_G2dTextCanvasInit(SceneTextCanvas *text, SceneCharCanvas *canvas, const void *font, int hSpace, int vSpace);
void HandleTextColorModeTag(unsigned short tag, void *info);
void DrawOrientedTaggedText(SceneTextCanvas *text, int x, int y, int color, const char *string,
                            void (*tagHandler)(unsigned short, void *), void *context);
void QueueCanvasToVram(CanvasSurface *surface, int target, int offset);
}

/* First BG character of the row labels: row r uses 44 characters from
 * ROW_LABEL_FIRST_TILE + 44 * r (22 x 2 tiles). */
#define ROW_LABEL_FIRST_TILE 0x320
#define ROW_LABEL_TILES 44
#define ROW_LABEL_WIDTH 22
#define ROW_LABEL_HEIGHT 2

/* Draws `text` as list row `row` on the BG of VRAM target `target`: maps
 * the row's 22 x 2 characters at (x, y) with `palette`, and draws the
 * text into one of the row label surfaces, filled with `fill` first. A
 * text drawn before reuses the surface that holds it; a new one takes the
 * next free surface and is remembered there. */
extern "C" void DrawCachedRowLabel(CompanyLabels *labels, int target,
                                                      int row, const char *text,
                                                      int palette, int fill,
                                                      int x, int y) {
  SceneCharCanvas chars;
  SceneTextCanvas canvas;
  unsigned char slot = labels->rowLabelCount;
  int found = 0;
  for (int i = 0; i < slot; ++i)
    if (labels->rowLabelTexts[i] == text) {
      slot = i;
      found = 1;
      break;
    }
  int layer = GetBackgroundLayerIndex(target);
  FillTilemapSequence(&gBgLayers[layer], x, y,
                  (ROW_LABEL_FIRST_TILE + ROW_LABEL_TILES * row) | (palette << 12),
                  ROW_LABEL_WIDTH, ROW_LABEL_HEIGHT);
  NNS_G2dCharCanvasInitForBG(&chars, labels->rowLabels[slot].pixels, ROW_LABEL_WIDTH,
                             ROW_LABEL_HEIGHT, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 0);
  ((const MenuCharCanvasMethods *)chars.methods)->clear(&chars, fill);
  DrawOrientedTaggedText(&canvas, 6, 4, 1, text, HandleTextColorModeTag, 0);
  QueueCanvasToVram(&labels->rowLabels[slot], target,
                  (ROW_LABEL_FIRST_TILE + ROW_LABEL_TILES * row) << 5);
  if (!found) {
    labels->rowLabelTexts[labels->rowLabelCount] = text;
    ++labels->rowLabelCount;
  }
}
