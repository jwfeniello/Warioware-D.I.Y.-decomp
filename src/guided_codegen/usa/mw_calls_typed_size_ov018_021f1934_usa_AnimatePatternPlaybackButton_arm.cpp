#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021a2c1c;
extern int target_021a2bfc;
extern u8 target_0220b5dc[];
void target_021f66a4(u8 *, int), target_021f4584(u8 *, int, int),
    target_021f7238(u8 *, int, int), target_021f6550(u8 *, int),
    target_021f3460(u8 *, int), target_021f6f18(u8 *), target_021f3560(u8 *),
    target_021f5ba0(u8 *, int), target_021f38f0(u8 *), target_021f374c(u8 *),
    target_021f4464(u8 *, int, short, short), target_021f6df4(u8 *, int, int);
short target_021f44b0(u8 *, int);
}
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
extern MemberCallbackRecord target_0220a244[];
u8 *target_020b6384(u8 *, u8 *, u8 *, int), *target_02088374(u8 *, int);
int target_0204f2b4(u8 *);
void target_0200d814(u8 *),
    target_0200d78c(u8 *, unsigned short, short, short, short, int, int),
    target_02037cf8(u8 *, u8 *, int, int), target_02005ba4(u8 *, int);
}

extern "C" void ov018_021f1934_usa_AnimatePatternPlaybackButton(u8 *s, u8 *w) {
  int end;
  u8 *p = w;
  if (w)
    p = target_020b6384(w, target_020c0544, target_020c0588, -1);
  if (s[0x209e8]) {
    int t = target_0204f2b4(target_02088374(*(u8 **)(s + 0x24d4), 405));
    end = t + target_0204f2b4(target_02088374(*(u8 **)(s + 0x24d4), 404));
    p[44] &= ~1;
    target_0200d814(p + 36);
    target_0200d78c(p + 36, 0, 405, 0, 0, 0, 1);
    target_0200d78c(p + 36, t, 404, 0, 0, 0, 9);
    target_0200d78c(p + 36, end, -1, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[49];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(p + 164) = cb;
    target_02037cf8(s, w, 1, 0);
    target_02005ba4(s + 0x25a0, 17);
  } else if (s[0x209e9]) {
    int t = target_0204f2b4(target_02088374(*(u8 **)(s + 0x24d4), 406));
    end = t + target_0204f2b4(target_02088374(*(u8 **)(s + 0x24d4), 403));
    p[44] &= ~1;
    target_0200d814(p + 36);
    target_0200d78c(p + 36, 0, 406, 0, 0, 0, 1);
    target_0200d78c(p + 36, t, 403, 0, 0, 0, 9);
    target_0200d78c(p + 36, end, -1, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[48];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(p + 164) = cb;
    target_02037cf8(s, w, 2, 0);
    target_02005ba4(s + 0x25a0, 18);
  } else {
    unsigned short t =
        target_0204f2b4(target_02088374(*(u8 **)(s + 0x24d4), 407));
    p[44] &= ~1;
    target_0200d814(p + 36);
    target_0200d78c(p + 36, 0, 407, 0, 0, 0, 1);
    target_0200d78c(p + 36, t, 401, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[47];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(p + 164) = cb;
    target_02037cf8(s, w, 0, 0);
    target_02005ba4(s + 0x25a0, 3);
  }
  s[88] |= 128;
}
