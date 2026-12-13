/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawBalloonAtWidth main_02045a5c_usa_Function
#define FillCanvasRange target_01ff83b0
#define CopyClampedBufferRange target_01ff8488
#define FillCanvas target_01ff8398
#define CopyTileRowsAndClearPadding target_02043444
#define MirrorSpriteTiles target_020434c4
#define GetSpriteTileNumber target_0200aa84
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned int u32;

/* The balloon's canvas is three 64 x 32 OBJ blocks side by side (1D
 * mapping): tile column v is in block v / 8 (0x400 bytes), at (v % 8) * 32
 * in each of its 4 tile rows, which are 0x100 bytes apart. */
#define TILE_OFS(v) (((v) / 8) * 0x400 + ((v) % 8) * 32)
#define BLOCK_BYTES 0x400
#define TILE_ROW_BYTES 0x100
#define LAST_TILE TILE_OFS(BALLOON_MAX_WIDTH - 1) /* 0x8e0 */

typedef void (*BlitFn)(void *, void *, int, int, int, int, int, u32);

extern "C" {
void CopyClampedBufferRange(CanvasSurface *, int, void *, int, void *);
void FillCanvas(CanvasSurface *, int);
void FillCanvasRange(CanvasSurface *, int, int, int);
void CopyTileRowsAndClearPadding(void *, void *, int, int, int, int, int, u32);
void MirrorSpriteTiles(void *, void *, int, int, int, int, int, u32);
int GetSpriteTileNumber(void *);
void UploadSpriteTilesToVram(int, void *, int, void *, int);

/* Draws the tutorial balloon `width` tiles wide into its canvas and sends
 * it to the body's tiles in sub OBJ VRAM: starts from the empty balloon,
 * clears the blocks past the width, and puts the end tiles at the width,
 * for the left speaker (side 0) from the left, for the right one mirrored
 * from the right. A width of 0 or 1 clears the canvas. */
void DrawBalloonAtWidth(TutorialBalloon *balloon, int side, u32 width) {
  CopyClampedBufferRange(&balloon->image, 0, balloon->blankImage.pixels, 0, (void *)balloon->blankImage.size);
  if (width > 1) {
    u8 *src = balloon->blankImage.pixels;
    u8 *dst = balloon->image.pixels;
    int a5 = 0, a6 = LAST_TILE;
    int a2, a3, a4;
    BlitFn fn;
    int i;
    if (side == BALLOON_SPEAKER_LEFT) {
      for (int j = 2; (int)width - 1 < j * 8; j--)
        FillCanvasRange(&balloon->image, j << 10, 0, BLOCK_BYTES);
      a2 = 0;
      a3 = TILE_OFS((int)width - 1);
      a4 = TILE_OFS((int)width - 2);
      fn = CopyTileRowsAndClearPadding;
    } else {
      for (int j = 0; (int)width - 1 < (2 - j) * 8; j++)
        FillCanvasRange(&balloon->image, j << 10, 0, BLOCK_BYTES);
      a2 = TILE_OFS(BALLOON_MAX_WIDTH - (int)width);
      a3 = LAST_TILE;
      a4 = TILE_OFS(BALLOON_MAX_WIDTH - ((int)width - 1));
      fn = MirrorSpriteTiles;
    }
    /* The same offsets in each of the 4 tile rows. */
    for (i = 0; i < 4; i++) {
      fn(dst, src, a2, a3, a4, a5, a6, width);
      a5 += TILE_ROW_BYTES;
      a6 += TILE_ROW_BYTES;
      a2 += TILE_ROW_BYTES;
      a3 += TILE_ROW_BYTES;
      a4 += TILE_ROW_BYTES;
    }
  } else {
    FillCanvas(&balloon->image, 0);
  }
  u8 *d = balloon->image.pixels;
  UploadSpriteTilesToVram(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, d,
                          GetSpriteTileNumber(balloon->body.image) * SCENE_OBJ_TILE_BYTES,
                          (void *)balloon->image.size, 0);
}
}
