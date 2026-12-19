/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollBalloonTextRows main_020431e0_usa_Function
#define MIi_CpuCopyFast target_020955c4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

struct Canvas {
  u8 *buf;
  u8 pad[8];
  u8 bpp;
};

extern "C" {
void MIi_CpuCopyFast(void *, void *, int);

/* Scrolls the text of the tutorial balloon up by 2 pixels, in pixel columns
 * x to x + w, and fills in at the bottom with colour 14, the balloon's
 * background. The canvas is four rows of OBJ tiles, laid out as 8 x 4-tile
 * sprites and a 4 x 4 one, so the tile below is `stride` tiles on; columns
 * that do not fill a tile go through a pixel mask. */
void ScrollBalloonTextRows(Canvas *cv, int x, int w) {
  if (cv == 0)
    return;
  int tsz = (cv->bpp * 8) / 8;
  int end = x + w;
  u8 *buf = cv->buf;
  int endA = (end + 7) & ~7;
  u32 fill = 0xeeeeeeee;
  int xA = x & ~7;
  for (int row = 0; row < 32; row += 8) {
    int top = row < 4 ? 4 - row : 0;
    int bot = 28 - row;
    if (bot > 8)
      bot = 8;
    int h = bot - top;
    for (int c = xA; c < endA; c += 8) {
      int tx = c / 8;
      int blk = tx / 8;
      int stride = blk == 3 ? 4 : 8;
      int tile = tx - blk * 8 + (row / 8) * stride + blk * 32;
      int left = c < x ? x - c : 0;
      int cnt = end - c;
      if (cnt > 8)
        cnt = 8;
      cnt -= left;
      u8 *t = buf + tile * (tsz * 8);
      if (cnt == 8 && h == 8 && row + 8 < 32) {
        MIi_CpuCopyFast(t + tsz * 2, t, (h - 2) * tsz);
        MIi_CpuCopyFast(t + stride * (tsz * 8), t + (h - 2) * tsz, tsz * 2);
      } else {
        u32 l4 = left * 4;
        int sh = 32 - (l4 + cnt * 4);
        u32 m = ((u32)-1 >> l4) << (sh + l4);
        u32 keep = ~(m >> sh);
        u32 mask = ~keep;
        u32 *p = (u32 *)(t + top * 4);
        u32 *pe = (u32 *)((u8 *)p + h * 4);
        if (row + 8 < 32) {
          u32 *lim = (u32 *)((u8 *)pe - 8);
          while (p < lim) {
            *p = (p[0] & keep) | (p[1] & mask);
            p++;
          }
          u32 *s = (u32 *)(t + stride * (tsz * 8));
          while (p < pe) {
            *p = (*p & keep) | (*s++ & mask);
            p++;
          }
        } else {
          u32 f = fill & mask;
          while (p < pe) {
            *p = f | (*p & keep);
            p++;
          }
        }
      }
    }
  }
}
}
