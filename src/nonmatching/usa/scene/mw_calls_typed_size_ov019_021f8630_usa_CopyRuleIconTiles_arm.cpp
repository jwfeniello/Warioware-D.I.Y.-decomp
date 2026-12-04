typedef unsigned char u8;
extern "C" {
extern u8 target_0220d0f6[], target_0220d0f7[], target_021a0ad0[];
extern short target_0220d0f2[], target_0220d0f4[];
int target_0200967c(u8 *, int, int);
void target_02008ec0(u8 *, int, int, int, int, int),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int);
}

extern "C" void ov019_021f8630_usa_CopyRuleIconTiles(u8 *s, int i) {
  int hw = target_0220d0f6[i * 64];
  int y = target_0220d0f4[i * 32];
  int hh = target_0220d0f7[i * 64];
  int x = target_0220d0f2[i * 32];
  int left = (x - hw) / 8;
  int top = (y - hh) / 8;
  target_0200906c(target_021a0ad0, left, top, (x + hw + 7) / 8 - left,
                  (y + hh + 7) / 8 - top, s + 10592, left, top);
}