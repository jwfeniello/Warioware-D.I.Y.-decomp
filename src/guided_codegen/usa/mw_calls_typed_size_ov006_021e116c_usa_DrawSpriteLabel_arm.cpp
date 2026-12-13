/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteLabel_021e116c ov006_021e116c_usa_DrawSpriteLabel
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define GetSpriteTileNumber target_0200aa84
#define MemClear target_020b68d0
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
#include "wwdiy/factory_settings.h"
extern "C" void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
extern "C" void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *,
                                Direction);
/* data_021a0a30: the font the labels are drawn with (not gFont, 021a0a38). */
extern "C" u8 target_021a0a30[];
extern "C" int GetSpriteTileNumber(u8 *);

/* The label: an 8 x 4-character canvas on the sprite's tiles in sub OBJ
 * VRAM, the text drawn at (32, 17) in colour 14. */
#define LABEL_WIDTH 8
#define LABEL_HEIGHT 4
#define LABEL_TEXT_X 32
#define LABEL_TEXT_Y 17
#define LABEL_TEXT_COLOR 14
#define LABEL_TEXT_FLAGS 0x412         /* NNSi_G2dTextCanvasDrawText origin and alignment */

/* Draws `text` onto the image of `sprite` (a sub screen sprite): clears
 * the sprite's characters and draws the text with the label font. The
 * direction follows the font's rotation flags, as NitroSystem's text
 * drawing does. */
extern "C" void DrawSpriteLabel_021e116c(FactoryScene *scene, FactorySprite *sprite,
                                                   const char *text) {
  int tile = GetSpriteTileNumber(sprite->image);
  CharCanvas chars;
  NNS_G2dCharCanvasInitForOBJ1D(&chars, (u8 *)(SCENE_SUB_OBJ_VRAM + (tile << 7)), LABEL_WIDTH,
                                LABEL_HEIGHT, MENU_CHAR_COLORMODE_16);
  chars.methods->clear(&chars, 0);
  TextCanvas canvasObj;
  canvasObj.characters = &chars;
  canvasObj.font = target_021a0a30;
  canvasObj.horizontalSpacing = 0;
  canvasObj.verticalSpacing = 2;
  Direction dir;
  void *font = canvasObj.font;
  MemClear(&dir, sizeof(dir));
  switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
  case 0:
  case 7:
    dir.x = 1;
    break;
  case 1:
  case 2:
    dir.y = 1;
    break;
  case 3:
  case 4:
    dir.x = -1;
    break;
  case 5:
  case 6:
    dir.y = -1;
    break;
  }

  NNSi_G2dTextCanvasDrawText(&canvasObj, LABEL_TEXT_X, LABEL_TEXT_Y, LABEL_TEXT_COLOR,
                             LABEL_TEXT_FLAGS, text, dir);
}
