/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExtractSurfacePixelMask itcm_01ff8d74_usa_ExtractSurfacePixelMask
#define GetTilePixelAddress target_020080c8
/* NAMES END */
typedef unsigned char u8;
struct Surface {
  u8 pad[12];
  int tilesPerRow;
  u8 misc[4];
  unsigned short expanded, unused;
  int left, right, top, bottom;
};
extern "C" u8 *GetTilePixelAddress(Surface *, int, int);

/* Draft, not matching yet. Turns the clip rectangle of a canvas surface into a
 * 1-bit mask, one byte for each 8 pixels of a tile row: a bit is set where the
 * pixel has `color` (the 4-bit case tests it in an odd way, see below). The
 * rectangle is taken in whole tiles. */
extern "C" void ExtractSurfacePixelMask(Surface *s, u8 *out,
                                                          int color) {
  const int left = s->left / 8, right = s->right / 8;
  const int top = s->top / 8, bottom = s->bottom / 8;
  u8 *pixels = GetTilePixelAddress(s, s->left, s->top);
  const int tileBytes = s->expanded ? 64 : 32;
  for (int y = top; y < bottom; ++y) {
    for (int x = left; x < right; ++x) {
      for (int row = 0; row < 8; ++row) {
        unsigned mask = 0;
        for (int bit = 0; bit < 8; ++bit) {
          unsigned set;
          if (s->expanded)
            set = (*pixels++ == color);
          else {
            // The packed path tests bit zero and selects alternating output
            // bits by color.
            set = (*pixels & 1) && color == ((bit & 1) ? 240 : 15);
            if (bit & 1)
              ++pixels;
          }
          mask = (mask << 1) | set;
        }
        *out++ = mask;
      }
    }
    pixels += (s->tilesPerRow - (right - left)) * tileBytes;
  }
}
