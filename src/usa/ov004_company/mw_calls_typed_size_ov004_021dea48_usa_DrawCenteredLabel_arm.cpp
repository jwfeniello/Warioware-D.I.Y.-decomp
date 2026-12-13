/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenteredLabel ov004_021dea48_usa_DrawCenteredLabel
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapSequence target_02009770
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define HandleTextColorModeTag target_0200b8a0
#define DrawOrientedTaggedText target_0200bf04
#define QueueCanvasToVram target_01ff87cc
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/company.h"

extern "C" {
int GetBackgroundLayerIndex(int target);
void FillTilemapSequence(BgLayer *layer, int x, int y, unsigned short firstTile, int width, int height);
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *canvas, void *characters, int width, int height, int colorMode);
void NNS_G2dTextCanvasInit(SceneTextCanvas *text, SceneCharCanvas *canvas, const void *font, int hSpace, int vSpace);
int NNSi_G2dFontGetTextWidth(const void *font, int hSpace, const char *string);
void HandleTextColorModeTag(unsigned short tag, void *info);
void DrawOrientedTaggedText(SceneTextCanvas *text, int x, int y, int color, const char *string,
                            void (*tagHandler)(unsigned short, void *), void *context);
void QueueCanvasToVram(CanvasSurface *surface, int target, int offset);
}

/* The centred label: 20 x 2 tiles mapped at (6, 9) from character 0x340,
 * palette 12 (0xC340), 160 pixels wide. */
#define CENTERED_LABEL_MAP 0xC340
#define CENTERED_LABEL_X 6
#define CENTERED_LABEL_Y 9
#define CENTERED_LABEL_WIDTH 20
#define CENTERED_LABEL_HEIGHT 2
#define CENTERED_LABEL_PIXELS 160
#define CENTERED_LABEL_VRAM 0x6800    /* 0x340 * 32 */

/* Draws `text` centred in the 160-pixel label on the BG of VRAM target
 * `target`, in the labels' own font (PatternFont02_S), colour 14 on 2. */
extern "C" void DrawCenteredLabel(CompanyLabels *labels, int target,
                                                     const char *text) {
  SceneCharCanvas chars;
  SceneTextCanvas canvas;
  FillTilemapSequence(&gBgLayers[GetBackgroundLayerIndex(target)], CENTERED_LABEL_X,
                  CENTERED_LABEL_Y, CENTERED_LABEL_MAP, CENTERED_LABEL_WIDTH,
                  CENTERED_LABEL_HEIGHT);
  NNS_G2dCharCanvasInitForBG(&chars, labels->centered.pixels, CENTERED_LABEL_WIDTH,
                             CENTERED_LABEL_HEIGHT, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, labels->font, 0, 0);
  ((const MenuCharCanvasMethods *)chars.methods)->clear(&chars, 2);
  int width = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text);
  DrawOrientedTaggedText(&canvas, (CENTERED_LABEL_PIXELS - width) / 2, 4, 14, text,
                         HandleTextColorModeTag, 0);
  QueueCanvasToVram(&labels->centered, target, CENTERED_LABEL_VRAM);
}
