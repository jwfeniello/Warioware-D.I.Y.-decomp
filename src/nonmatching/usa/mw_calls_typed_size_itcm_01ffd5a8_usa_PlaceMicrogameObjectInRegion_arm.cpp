typedef unsigned char u8;
#define F(p, n) (*(int *)((p) + (n)))
extern "C" {
int target_02030fec(u8 *, int), target_02030964(u8 *, int),
    target_01ff80b4(u8 *, int, int), target_01ff97f0(u8 *, u8 *, u8 *, int);
}
static inline int pixel(int pos) { return (pos + 0x10000000) / 4096 - 65536; }

extern "C" void itcm_01ffd5a8_usa_PlaceMicrogameObjectInRegion(u8 *s, int id,
                                                               int x1, int y1,
                                                               int x2, int y2,
                                                               int unrestricted,
                                                               int attempts) {
  int offset = id * 0x2a14;
  u8 *o = s + offset, *obj = s + 0x50 + offset;
  F(obj, 0x34) = x1;
  F(obj, 0x38) = y1;
  F(obj, 0x3c) = x2;
  F(obj, 0x40) = y2;
  int side = (target_02030fec(*(u8 **)s, id) + 1) * 16;
  u8 *b = o + F(o, 0xa4) * 4;
  int left = x1 + side / 2 - F(b, 0x110),
      bottom = y2 - side / 2 + F(b, 0x130) + 1,
      right = x2 - side / 2 + F(b, 0x100) + 1,
      top = y1 + side / 2 - F(b, 0x120);
  if (left > right)
    left = right = (left + right) / 2;
  if (top > bottom)
    top = bottom = (top + bottom) / 2;
  int x = 0, y = 0;
  if (unrestricted) {
    x = target_01ff80b4(s + 0x2779c, left, right);
    y = target_01ff80b4(s + 0x2779c, top, bottom);
  } else {
    int best = 0;
    for (int n = 0; n < attempts; ++n) {
      int cx = target_01ff80b4(s + 0x2779c, left, right),
          cy = target_01ff80b4(s + 0x2779c, top, bottom);
      F(o, 0x58) = cx << 12;
      F(o, 0x5c) = cy << 12;
      int overlap = 0, nearest = 4096;
      for (x1 = 0; x1 < 15; ++x1) {
        if (x1 == id || !target_02030964(*(u8 **)s, x1))
          continue;
        u8 *other = s + 0x50 + x1 * 0x2a14;
        if (F(other, 8) == 0x10000000 || F(other, 12) == 0x10000000)
          continue;
        if (target_01ff97f0(obj, *(u8 **)s, other, 1))
          overlap = 1;
        int dx = cx - pixel(F(other, 8)), dy = cy - pixel(F(other, 12));
        int dist = dx * dx + dy * dy;
        if (dist < nearest)
          nearest = dist;
      }
      if (!overlap) {
        x = cx;
        y = cy;
        break;
      }
      if (nearest >= best) {
        best = nearest;
        x = cx;
        y = cy;
      }
    }
  }
  F(o, 0x58) = x << 12;
  F(o, 0x5c) = y << 12;
  F(o, 0x98) = 0;
  F(o, 0x9c) = 0;
}