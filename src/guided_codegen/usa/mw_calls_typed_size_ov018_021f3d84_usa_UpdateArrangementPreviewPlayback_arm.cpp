typedef unsigned char u8;
typedef signed char s8;
extern "C" {
extern u8 *target_021a2c1c, target_021a2b75;
extern int target_021a2bf4, target_021a2bfc, target_021a2c0c;
int target_021f7928(u8 *), target_021f78a0(u8 *);
void target_02034728(void *, int), target_020346e8(void *, int),
    target_021f6df4(u8 *, int, int), target_021f42e8(u8 *, int, int, int),
    target_021f41a4(u8 *, int, int, int, int), target_0200aa2c(void *, short),
    target_0200d814(void *), target_0200d730(void *, int, int);
}
static inline int tempo(u8 *s) {
  int t = target_021f78a0(s);
  return t == -1 ? 120 : t * 10 + 60;
}
static inline int delta(u8 *s) { return *(int *)(s + (*(int **)s)[-3] + 28); }
#define I(off) (*(int *)(s + (off)))

extern "C" void ov018_021f3d84_usa_UpdateArrangementPreviewPlayback(u8 *s) {
  if (!I(0x1bd50))
    target_02034728(s + 0x1c5e4, delta(s));
  int now = I(0x1c5f8) / tempo(s) * 120;
  int t = tempo(s);
  if (now >= target_021a2c1c[2] * 0xf0000 / t * 120 && !target_021f7928(s)) {
    target_021f6df4(s, 0, 0);
    target_020346e8(s + 0x1c5e4, 0);
  }
  if (!s[0x1c5fc])
    return;
  if (target_021f7928(s)) {
    int beat = I(0x1c5f0);
    if (beat >= (target_021a2bf4 + 1) * 32 || beat < target_021a2bf4 * 32) {
      target_020346e8(s + 0x1c5e4, target_021a2bf4 * 32);
      target_02034728(s + 0x1c5e4, delta(s));
    }
  } else if (I(0x1c5f0) >= target_021a2c1c[2] * 32) {
    target_020346e8(s + 0x1c5e4, 0);
    target_02034728(s + 0x1c5e4, delta(s));
  }
  int next = I(0x1c5f8) / 0xf0000;
  if (!target_021f7928(s) && next != target_021a2bfc)
    target_021f6df4(s, next, 0);
  int beat = I(0x1c5f0), bar = beat / 32, step = beat % 32;
  s8 *p = (s8 *)(target_021a2c1c + 7) + bar * 276;
  int played = 0;
  if ((s[0x1c5d0] && s[0x1c5d2]) || target_021a2b75) {
    int track = I(0x209ec);
    if (target_021a2b75)
      track = target_021a2c0c;
    if (track == 4) {
      for (int i = 0; i < 4; ++i) {
        int n = (p + step + i * 32)[128];
        if (n != -1) {
          target_021f42e8(s, bar, 15, n);
          played = 1;
        }
      }
    } else {
      int n = (p + track * 32)[step];
      if (n != -1) {
        target_021f41a4(s, bar, track + 11, track, n);
        played = 1;
      }
    }
  } else {
    for (int i = 0; i < 4; ++i) {
      int n = (p + step)[i * 32];
      if (n != -1) {
        target_021f41a4(s, bar, i + 11, i, n);
        played = 1;
      }
    }
    for (int i = 0; i < 4; ++i) {
      int n = (p + step + i * 32)[128];
      if (n != -1) {
        target_021f42e8(s, bar, 15, n);
        played = 1;
      }
    }
  }
  if (played) {
    target_0200aa2c(s + 0xdadc, 144);
    target_0200d814(s + 0xda38);
    target_0200d730(s + 0xda38, 0, -1);
    target_0200d730(s + 0xda38, 9, 143);
    target_0200aa2c(s + 0xdc4c, 147);
    target_0200d814(s + 0xdba8);
    target_0200d730(s + 0xdba8, 0, -1);
    target_0200d730(s + 0xdba8, 9, 146);
    target_02034728(s + 0x1c5e4, 0);
  }
}
