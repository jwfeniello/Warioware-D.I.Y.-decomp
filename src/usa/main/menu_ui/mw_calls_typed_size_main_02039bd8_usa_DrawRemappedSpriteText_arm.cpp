/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRemappedSpriteText main_02039bd8_usa_DrawRemappedSpriteText
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define CountUtf8Characters target_02001174
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define DestructImageBuffer target_01ff81fc
#define MIi_CpuCopyFast target_020955c4
#define DrawRemappedSpriteText_data_020b7f0c target_020b7f0c
/* NAMES END */
#include "generated/text_direction.h"
#include "wwdiy/menu_ui.h"
extern "C" {
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
}

extern "C" void CountUtf8Characters(const char *), ConstructImageBuffer(CanvasSurface *),
    InitCanvasSurface(CanvasSurface *, int, int), DestructImageBuffer(CanvasSurface *),
    MIi_CpuCopyFast(const u8 *, u8 *, int);
/* A colour index map applied to every pixel when `remap` is set. */
extern "C" u8 DrawRemappedSpriteText_data_020b7f0c[];

#define SPRITE_TEXT_COLUMNS 32         /* the text image, in characters */
#define SPRITE_TEXT_ROWS 4
/* 32 x 4 characters of 32 bytes (4 bits per pixel). */
#define SPRITE_TEXT_BYTES 4096
#define SPRITE_ENGINE_MASK (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE)

/* Draws `text` centred at x 128, y 16 in `color` into a 32 x 4-character
 * image, optionally maps every pixel through the table at 020b7f0c, and
 * copies the image to the sprite's OBJ characters (main or sub VRAM by the
 * sprite's target) or, if given, to `destination`'s pixels. */
extern "C" void DrawRemappedSpriteText(
    MenuSprite *sprite, void *font, const char *text, CanvasSurface *destination,
    int color, u8 remap) {
  CharCanvas characters;
  TextCanvas canvas;
  CanvasSurface image;
  CountUtf8Characters(text);
  int tile = GetSpriteTileNumber(sprite->image);
  unsigned base = ((sprite->target & SPRITE_ENGINE_MASK) == GRAPHICS_MAIN_ENGINE)
                      ? SCENE_MAIN_OBJ_VRAM + tile * SCENE_OBJ_TILE_BYTES
                      : SCENE_SUB_OBJ_VRAM + tile * SCENE_OBJ_TILE_BYTES;
  u8 *out = (u8 *)base;
  if (destination)
    out = destination->pixels;
  ConstructImageBuffer(&image);
  InitCanvasSurface(&image, SPRITE_TEXT_COLUMNS, SPRITE_TEXT_ROWS);
  NNS_G2dCharCanvasInitForOBJ1D(&characters, image.pixels, SPRITE_TEXT_COLUMNS,
                                SPRITE_TEXT_ROWS, MENU_CHAR_COLORMODE_16);
  characters.methods->clear(&characters, 0);
  NNS_G2dTextCanvasInit(&canvas, &characters, font, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 128, 16, color, MENU_TEXT_CENTERED, text,
                  NNSi_G2dGetTextDirection(canvas.font));
  if (remap) {
    u8 *p = image.pixels;
    for (int i = 0; i < SPRITE_TEXT_BYTES; i++, p++)
      *p = DrawRemappedSpriteText_data_020b7f0c[*p];
  }
  MIi_CpuCopyFast(image.pixels, out, SPRITE_TEXT_BYTES);
  DestructImageBuffer(&image);
}
