typedef unsigned char u8;
extern "C" {
extern u8 target_0220d0f6[], target_0220d0f7[], target_021a0ad0[];
extern short target_0220d0f2[], target_0220d0f4[];
int target_0200967c(u8 *, int, int);
void target_02008ec0(u8 *, int, int, int, int, int),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int);
}

extern "C" void ov019_021f8574_usa_DrawRuleIconTiles(u8 *s, int i) {
  int left, top, hh, y, hw, o, x;
  o = i * 64;
  hw = target_0220d0f6[o];
  x = *(short *)((u8 *)target_0220d0f2 + o);
  hh = target_0220d0f7[o];
  y = *(short *)((u8 *)target_0220d0f4 + o);
  left = (x - hw) / 8;
  top = (y - hh) / 8;
  int tile = target_0200967c(s + 0x2938, 8, 8);
  target_02008ec0(target_021a0ad0, left, top, (x + hw + 7) / 8 - left,
                  (y + hh + 7) / 8 - top, tile);
}