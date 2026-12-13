/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCachedSpriteLabel ov004_021deb3c_usa_DrawCachedSpriteLabel
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define NNSi_G2dFontGetTextHeight target_0208a158
#define HandleTextColorModeTag target_0200b8a0
#define DrawOrientedTaggedText target_0200bf04
#define QueueCanvasToVram target_01ff87cc
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/company.h"

extern "C" {
int GetSpriteTileNumber(void *image);
void NNS_G2dCharCanvasInitForOBJ1D(SceneCharCanvas *canvas, void *characters, int width, int height, int colorMode);
void NNS_G2dTextCanvasInit(SceneTextCanvas *text, SceneCharCanvas *canvas, const void *font, int hSpace, int vSpace);
int NNSi_G2dFontGetTextWidth(const void *font, int hSpace, const char *string);
int NNSi_G2dFontGetTextHeight(const void *font, int vSpace, const char *string);
void HandleTextColorModeTag(unsigned short tag, void *info);
void DrawOrientedTaggedText(SceneTextCanvas *text, int x, int y, int color, const char *string,
                            void (*tagHandler)(unsigned short, void *), void *context);
void QueueCanvasToVram(CanvasSurface *surface, int target, int offset);
}

/* A sprite label: 10 x 2 OBJ tiles, 80 x 17 pixels of text area. */
#define SPRITE_LABEL_WIDTH 10
#define SPRITE_LABEL_HEIGHT 2
#define SPRITE_LABEL_PIXELS_X 80
#define SPRITE_LABEL_PIXELS_Y 17

/* Draws `text` centred into the characters of `sprite` (OBJ VRAM target
 * `target`), filled with `fill` and drawn in `color`. As in
 * DrawCachedRowLabel, a text drawn before reuses the label surface that
 * holds it and a new one takes the next free surface. */
extern "C" void DrawCachedSpriteLabel(CompanyLabels *labels, int target,
                                                         MenuSprite *sprite,
                                                         const char *text,
                                                         int fill, int color) {
  SceneCharCanvas chars;
  SceneTextCanvas canvas;
  unsigned char slot = labels->spriteLabelCount;
  int found = 0;
  for (int i = 0; i < slot; ++i)
    if (labels->spriteLabelTexts[i] == text) {
      slot = i;
      found = 1;
      break;
    }
  int tile = GetSpriteTileNumber(sprite->image);
  NNS_G2dCharCanvasInitForOBJ1D(&chars, labels->spriteLabels[slot].pixels, SPRITE_LABEL_WIDTH,
                                SPRITE_LABEL_HEIGHT, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 0);
  ((const MenuCharCanvasMethods *)chars.methods)->clear(&chars, fill);
  int width = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text);
  int height = NNSi_G2dFontGetTextHeight(canvas.font, canvas.verticalSpacing, text);
  DrawOrientedTaggedText(&canvas, (SPRITE_LABEL_PIXELS_X - width) / 2,
                         (SPRITE_LABEL_PIXELS_Y - height) / 2, color, text,
                         HandleTextColorModeTag, 0);
  /* SCENE_OBJ_TILE_BYTES per OBJ tile */
  QueueCanvasToVram(&labels->spriteLabels[slot], target, tile << 7);
  if (!found) {
    labels->spriteLabelTexts[labels->spriteLabelCount] = text;
    ++labels->spriteLabelCount;
  }
}
