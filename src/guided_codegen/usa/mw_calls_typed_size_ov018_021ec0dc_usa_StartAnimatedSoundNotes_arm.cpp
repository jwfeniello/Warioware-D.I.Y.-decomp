#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
struct W {
  u8 bytes[368];
};
extern "C" {
extern CB target_02207820[];
extern u8 target_021a0ad0[], target_01ffe200[];
extern const short target_021fb10a[];
int target_01ff80b4(u8 *, int, int), target_01ff80d8(u8 *, int, int, int);
void target_02008f1c(u8 *, int, void *, int, int), target_0200f274(u8 *, int),
    target_0200ea20(u8 *, int), target_0200aa2c(u8 *, short),
    target_0200d814(u8 *),
    target_0200d75c(u8 *, unsigned short, short, short, short, int);
}

extern "C" void ov018_021ec0dc_usa_StartAnimatedSoundNotes(u8 *s) {
  target_02008f1c(target_021a0ad0, 0, *(void **)(s + 0x2550), 0,
                  *(unsigned short *)(s + 0x2554));
  CB a = target_02207820[56];
  a.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x94) = a;
  target_0200f274(s + 56, 60);
  CB b = target_02207820[55];
  b.encodedThisAdjustment -= 112;
  *(CB *)(s + 0xec) = b;
  s[88] |= 128;
  target_0200ea20(s + 0x1cf5c, 0);
  target_0200ea20(s + 0x1f424, 1);
  for (int i = 0; i < 10; ++i) {
    int t = target_01ff80b4(target_01ffe200, -10, 10);
    short x = target_01ff80d8(target_01ffe200, 60, 180, 3);
    short y = target_01ff80d8(target_01ffe200, 24, 144, 3);
    u8 *p = s + i * 368;
    u8 *w = s + 0x1f4fc + i * 368;
    *(short *)(p + 0x1f510) = 0;
    *(short *)(p + 0x1f512) = 0;
    target_0200aa2c(w + 200, target_01ff80b4(target_01ffe200, 0, 2) + 373);
    target_0200d814(w + 36);
    target_0200d75c(w + 36, 0, -1, x, y, 1);
    target_0200d75c(w + 36, t + 25, 376, x, y, 5);
    target_0200d75c(w + 36, t + 35, 377, 12, target_021fb10a[i], 1);
  }
}
