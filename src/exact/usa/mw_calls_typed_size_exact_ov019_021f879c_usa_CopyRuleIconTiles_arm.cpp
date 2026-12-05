typedef unsigned char u8;
extern "C" {
extern u8 target_0220c2f6[], target_0220c2f7[], target_021a0ad0[];
extern short target_0220c2f2[], target_0220c2f4[];
int target_0200967c(u8 *, int, int);
void target_02008ec0(u8 *, int, int, int, int, int),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int);
}

extern "C" void ov019_021f879c_usa_CopyRuleIconTiles(u8 *s, int i) {
  int o = i * 64;
  u8 hw = target_0220c2f6[o];
  short x = *(short *)((u8 *)target_0220c2f2 + o);
  u8 hh = target_0220c2f7[o];
  short y = *(short *)((u8 *)target_0220c2f4 + o);
  u8 *d = s + 10612;
  int l0 = x - hw;
  int r0 = x + hw;
  int t0 = y - hh;
  int b0 = y + hh;
  int left = l0 / 8;
  int top = t0 / 8;
  target_0200906c(target_021a0ad0, left, top, (r0 + 7) / 8 - left,
                  (b0 + 7) / 8 - top, d, left, top);
}
