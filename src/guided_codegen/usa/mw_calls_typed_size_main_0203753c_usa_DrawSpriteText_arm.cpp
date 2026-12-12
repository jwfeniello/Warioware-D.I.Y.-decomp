/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteText_0203753c main_0203753c_usa_DrawSpriteText
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
// (image): the OBJ character number of the sprite image's first tile.
int GetSpriteTileNumber(u8 *);
// (canvas, characters, width, height, colour bits): a character canvas
// over OBJ characters in 1D mapping.
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
// NNS_G2dTextCanvasInit: (text canvas, character canvas, font, spacing x, y).
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
// (canvas, x, y, colour, alignment flags, text, direction).
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
}
#define TEXT_COLOR_BITS 4
// Text placement flags, probably NNS_G2D_VERTICALORIGIN_MIDDLE with
// NNS_G2D_HORIZONTALORIGIN_CENTER (centred on x, y) or _LEFT (starting at
// x), and NNS_G2D_HORIZONTALALIGN_CENTER.
#define TEXT_CENTRED 0x212
#define TEXT_FROM_LEFT 0x20a

// Draws `text` centred into the 10 x 2 OBJ characters of a sub-screen
// sprite widget's image, colour 1 on a cleared background.
extern "C" void DrawSpriteText_0203753c(SceneSprite *sprite, const char *text) {
  CharCanvas characters;
  TextCanvas canvas;
  int tile = GetSpriteTileNumber(sprite->image);
  unsigned base = SCENE_SUB_OBJ_VRAM;
  NNS_G2dCharCanvasInitForOBJ1D(&characters, (u8 *)(base + tile * SCENE_OBJ_TILE_BYTES), 10, 2,
                                TEXT_COLOR_BITS);
  characters.methods->clear(&characters, 0);
  target_0203734c(&canvas, &characters, gFont, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 39, 9, 1, TEXT_CENTRED, text,
                             NNSi_G2dGetTextDirection(canvas.font));
}
