/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerSlotTitle ov008_021e2bc4_usa_ast
#define DrawOrientedText target_020175e4_a6
#define GetSpriteTileNumber target_0200aa84_a1
#define NNS_G2dTextCanvasInit target_0203734c_a5
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4_a5
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/makermatic.h"

extern int GetSpriteTileNumber(void *image);
extern void DrawOrientedText(SceneTextCanvas *canvas, int x, int y, int a, int flags, const char *text);
extern void NNS_G2dTextCanvasInit(SceneTextCanvas *text, SceneCharCanvas *canvas, void *font, int horizontalSpacing, int verticalSpacing);
extern void NNS_G2dCharCanvasInitForOBJ1D(SceneCharCanvas *canvas, int characters, int width, int height, int colorMode);

/* The VRAM target bits of a sprite (MakerMaticSprite.target) that pick the
 * main engine. */
#define TARGET_ENGINE_MASK 0x30
#define TARGET_MAIN_ENGINE 0x10

/* Draws `text` into a sprite's OBJ characters as a 10 x 2-character text
 * (the slots' titles): the canvas is cleared to colour 0, and the text is
 * drawn with gFont at (40, 8) with DrawOrientedText flags 0x412. As
 * DrawRecordSlotTextAlt, which draws 16 x 4 characters. */
void DrawMakerSlotTitle(MakerMatic *scene, MakerMaticSprite *sprite, const char *text)
{
  int characters;
  SceneCharCanvas canvas;
  SceneTextCanvas textCanvas;
  characters = GetSpriteTileNumber(sprite->image);
  if ((sprite->target & TARGET_ENGINE_MASK) == TARGET_MAIN_ENGINE)
  {
    characters = (characters * SCENE_OBJ_TILE_BYTES) + SCENE_MAIN_OBJ_VRAM;
  }
  else
  {
    characters = (characters * SCENE_OBJ_TILE_BYTES) + SCENE_SUB_OBJ_VRAM;
  }
  NNS_G2dCharCanvasInitForOBJ1D(&canvas, characters, 10, 2, MENU_CHAR_COLORMODE_16);
  ((const MenuCharCanvasMethods *)canvas.methods)->clear(&canvas, 0);
  NNS_G2dTextCanvasInit(&textCanvas, &canvas, gFont, 0, 6);
  DrawOrientedText(&textCanvas, 0x28, 8, 1, 0x412, text);
  return;
}
