/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WritePackedTileRegion itcm_01ff8bc4_usa_WritePackedTileRegion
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

extern "C" void WritePackedTileRegion(Surface *s,
                                                        u8 *packed) {
  int top, left, right, bottom;
  left = s->left / 8;
  right = s->right / 8;
  top = s->top / 8;
  bottom = s->bottom / 8;
  u8 *p = GetTilePixelAddress(s, s->left, s->top);
  if (!s->expanded) {
    for (; top < bottom; ++top) {
      for (int x = left; x < right; ++x) {
        for (int i = 0; i < 32; ++i) {
          *p++ = *packed++;
        }
      }
      p += (left + (s->tilesPerRow - right)) * 32;
    }
    return;
  }
  for (; top < bottom; ++top) {
    for (int x = left; x < right; ++x) {
      for (int i = 0; i < 32; ++i) {
        unsigned value = *packed++;
        p[0] = value & 15;
        p[1] = value >> 4;
        p += 2;
      }
    }
    p += (left + (s->tilesPerRow - right)) * 64;
  }
}
