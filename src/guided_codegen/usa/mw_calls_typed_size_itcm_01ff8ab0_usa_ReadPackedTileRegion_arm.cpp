typedef unsigned char u8;
struct Surface {
  u8 pad[12];
  int tilesPerRow;
  u8 misc[4];
  unsigned short expanded, unused;
  int left, right, top, bottom;
};
extern "C" u8 *target_020080c8(Surface *, int, int);

extern "C" void itcm_01ff8ab0_usa_ReadPackedTileRegion(Surface *s, u8 *packed) {
  if (!packed)
    return;
  int top, left, right, bottom;
  left = s->left / 8;
  right = s->right / 8;
  top = s->top / 8;
  bottom = s->bottom / 8;
  u8 *p = target_020080c8(s, s->left, s->top);
  if (!p)
    return;
  if (!s->expanded) {
    for (; top < bottom; ++top) {
      for (int x = left; x < right; ++x) {
        for (int i = 0; i < 32; ++i) {
          *packed++ = *p++;
        }
      }
      p += (left + (s->tilesPerRow - right)) * 32;
    }
    return;
  }
  for (; top < bottom; ++top) {
    for (int x = left; x < right; ++x) {
      for (int i = 0; i < 32; ++i) {
        u8 val = p[0] | (p[1] << 4);
        p += 2;
        *packed++ = val;
      }
    }
    p += (left + (s->tilesPerRow - right)) * 64;
  }
}
