/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildFrameContactMask itcm_01ff9260_usa_BuildFrameContactMask
#define GetObjectFrameTiles_020314c0 target_020314c0
#define GetObjectSize target_02030fec
/* NAMES END */
#include "wwdiy/microgame.h"

#define GetObjectFrameTiles GetObjectFrameTiles_020314c0
#define GetObjectAnimationByte GetObjectSize
extern "C" {
u8 *GetObjectFrameTiles(u8 *game, int object, int art, int frame);
int GetObjectAnimationByte(u8 *game, int object);  // size: (n + 1) * 16 px
}

// Builds the 64x64 contact mask of one animation frame: one bit per pixel
// that is not transparent (colour 0). The art is 4-bit tiles of 8x8 pixels.
extern "C" void BuildFrameContactMask(MicrogameObject *object, u8 *game,
                                                        int anim, int frame) {
  MaskRow *rows = object->masks[anim][frame].rows;
  for (int i = 0; i < 64; ++i)
    rows[i] = 0;
  u8 *pixels = GetObjectFrameTiles(game, object->index, anim, frame);
  if (!pixels)
    return;
  int tiles = (GetObjectAnimationByte(game, object->index) + 1) * 2;
  for (int y = 0; y < tiles; ++y) {
    for (int x = 0; x < tiles; ++x) {
      u8 *p = pixels + 32 * (x + y * tiles);
      for (int line = 0; line < 8; ++line) {
        // Byte x of the row holds the eight pixels of this tile line.
        u8 *out = (u8 *)&rows[y * 8 + line] + x;
        if (p[0] & 15)
          *out |= 1;
        if (p[0] & 240)
          *out |= 2;
        if (p[1] & 15)
          *out |= 4;
        if (p[1] & 240)
          *out |= 8;
        if (p[2] & 15)
          *out |= 16;
        if (p[2] & 240)
          *out |= 32;
        if (p[3] & 15)
          *out |= 64;
        if (p[3] & 240)
          *out |= 128;
        p += 4;
      }
    }
  }
}
