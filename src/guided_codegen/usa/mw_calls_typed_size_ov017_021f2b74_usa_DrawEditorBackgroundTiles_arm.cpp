/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBackgroundUnderObject ov017_021f2b74_usa_DrawEditorBackgroundTiles
#define GetTiledPixelAddress_0200811c target_0200811c
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define FillCanvas target_01ff8398
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject; /* object being edited */
void FillCanvas(GraphicsCanvas *, int);
u8 *GetTiledPixelAddress_0200811c(u8 *pixels, int x, int y, int widthTiles);
}

/* Microgame data (game = gSaveManagerHigh.game). */
#define GAME_BACKGROUND 0x100       /* 192x128 background, 4 bpp, 24 tiles a row */
#define GAME_OBJECTS 0xB104         /* 15 object records of 0x88 bytes */
#define OBJECT_RECORD_SIZE 0x88
#define OBJECT_X 0x85               /* s8, probably the object's position */
#define OBJECT_Y 0x86               /* relative to the screen centre */
#define BACKGROUND_WIDTH 192
#define BACKGROUND_HEIGHT 128
#define OUTSIDE_PIXEL 0xC0          /* written outside the background */

/* GetTiledPixelAddress_0200811c through an inline template (see below). */
template <class A0, class A1, class A2, class A3>
inline u8 *backgroundTile(const A0 &image, const A1 &x, const A2 &y, A3 width) {
  return GetTiledPixelAddress_0200811c(image, x, y, width);
}

/* Copies the 64x64 part of the microgame background under the edited
 * object (top left at (64 + x, 32 + y) of the object record) into
 * backgroundUnderObject, tile by tile (8x8 tiles, one byte a pixel). The background
 * pixel goes into the high nibble; pixels outside it get OUTSIDE_PIXEL.
 * Both branches of the odd x test outside the background write the same
 * value, and the even pixel is read through backgroundTile: one store or a
 * direct call compiles differently. */
extern "C" void CopyBackgroundUnderObject(GraphicsEditor *editor) {
  u8 *game = gSaveManagerHigh.game;
  u8 *object = game + GAME_OBJECTS + gGraphicsEditObject * OBJECT_RECORD_SIZE;
  int left = 64 + *(signed char *)(object + OBJECT_X);
  int top = 32 + *(signed char *)(object + OBJECT_Y);
  u8 *dst = editor->backgroundUnderObject.surface.pixels;
  FillCanvas(&editor->backgroundUnderObject, 0);
  for (int ty = 0; ty < 8; ty++)
    for (int tx = 0; tx < 8; tx++) {
      int py;
      int baseY = top + ty * 8;
      int px;
      int y;
      for (py = 0; py < 8; py++) {
        y = py + baseY;
        if (y < -1) {
          dst += 8;
          continue;
        }
        if (y > BACKGROUND_HEIGHT) {
          dst += (8 - py) * 8;
          break;
        }
        for (px = 0; px < 8; px++) {
          int x = px + (left + tx * 8);
          if (x < -1) {
            dst++;
            continue;
          }
          if (x > BACKGROUND_WIDTH) {
            dst += 8 - px;
            break;
          }
          if (x <= -1 || x >= BACKGROUND_WIDTH || y <= -1 || y >= BACKGROUND_HEIGHT) {
            if ((left + px) & 1) {
              *dst++ = OUTSIDE_PIXEL;
            } else {
              *dst++ = OUTSIDE_PIXEL;
            }
          } else if ((left + px) & 1) {
            *dst++ = *GetTiledPixelAddress_0200811c(game + GAME_BACKGROUND, x, y, 24) & 0xF0;
          } else {
            *dst++ = (*backgroundTile(game + GAME_BACKGROUND, x, y, 24) & 0xF) << 4;
          }
        }
      }
    }
}
