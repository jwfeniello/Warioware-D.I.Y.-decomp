/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildObjectAnimationTiles main_02034190_usa_BuildObjectAnimationTiles
#define MIi_CpuCopyFast target_020955c4
#define GetObjectSize target_02030fec
#define GetObjectFrameTileCount target_0203127c
#define GetObjectArtFrameCount target_02031458
#define GetObjectFrameTile target_020310dc
#define GetObjectFrameTiles_02031498 target_02031498
#define MIi_CpuClearFast target_02095568
#define IsObjectSlotUsed target_02030964
/* NAMES END */
#include "wwdiy/microgame_engine.h"
extern "C" {
void MIi_CpuClearFast(unsigned value, void *destination, unsigned size),
    MIi_CpuCopyFast(const void *source, void *destination, unsigned size);
// GetObjectSize: the art size n; GetObjectFrameTileCount: the art
// blocks of one frame, (n + 1)^2; GetObjectArtFrameCount: an art's frame
// count; GetObjectFrameTile: a frame's first art block;
// GetObjectFrameTiles_02031498: that block's pixels in the game.
int IsObjectSlotUsed(u8 *, int), GetObjectSize(u8 *, int),
    GetObjectFrameTileCount(u8 *, int), GetObjectArtFrameCount(u8 *, int, int),
    GetObjectFrameTile(u8 *, int, int, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
}

// A 48 x 48 frame in the game is 6 x 6 8x8 tiles, row by row (0xc0 bytes a
// row). COPY_48 copies `count` tiles of tile row `row` from tile column
// `column` to `offset` bytes into the frame's place in the tile buffer.
#define TILE_BYTES 32
#define ROW_48 (6 * TILE_BYTES)
#define COPY_48(row, column, offset, count)                                    \
  MIi_CpuCopyFast(src + (row) * ROW_48 + (column) * TILE_BYTES,                      \
            display->objectTiles + (block << DISPLAY_BLOCK_SHIFT) + (offset),  \
            (count) * TILE_BYTES)

// Fills the display's object tile buffer from the game: every frame of
// every art of every used object goes to its art block's place
// (block << 7). Frames of 48 x 48 art are rearranged into the four OBJs
// BuildObjectSpriteAttributes draws: the 32x32 part (tile rows 0-3,
// columns 0-3), the 16x32 part (rows 0-3, columns 4-5), the 32x16 part
// (rows 4-5, columns 0-3) and the 16x16 part (rows 4-5, columns 4-5).
// Other frames are copied as they are.
extern "C" void BuildObjectAnimationTiles(MicrogameDisplay *display) {
  if (!display->game)
    return;
  MIi_CpuClearFast(0, display->objectTiles, DISPLAY_OBJECT_TILES_SIZE);
  for (int object = 0; object < MICROGAME_OBJECTS; object++) {
    if (IsObjectSlotUsed(display->game, object)) {
      int artSize = GetObjectSize(display->game, object);
      unsigned size = GetObjectFrameTileCount(display->game, object) << DISPLAY_BLOCK_SHIFT;
      for (int art = 0; art < MICROGAME_ARTS; art++) {
        int count = GetObjectArtFrameCount(display->game, object, art);
        for (int frame = 0; frame < count; frame++) {
          int block = GetObjectFrameTile(display->game, object, art, frame);
          u8 *src = GetObjectFrameTiles_02031498(display->game, object, art, frame);
          if (artSize == DISPLAY_ART_SIZE_48) {
            COPY_48(0, 0, 0x0, 4);
            COPY_48(1, 0, 0x80, 4);
            COPY_48(2, 0, 0x100, 4);
            COPY_48(3, 0, 0x180, 4);
            COPY_48(0, 4, 0x200, 2);
            COPY_48(1, 4, 0x240, 2);
            COPY_48(2, 4, 0x280, 2);
            COPY_48(3, 4, 0x2c0, 2);
            COPY_48(4, 0, 0x300, 4);
            COPY_48(5, 0, 0x380, 4);
            COPY_48(4, 4, 0x400, 2);
            COPY_48(5, 4, 0x440, 2);
          } else
            MIi_CpuCopyFast(src, display->objectTiles + (block << DISPLAY_BLOCK_SHIFT), size);
        }
      }
    }
  }
}
