typedef unsigned char u8;
struct Cue {
  int frame, top, bottom;
};
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 gap[0x124];
  unsigned secondary;
};
struct Resource {
  u8 bytes[12];
};
extern "C" {
extern u8 target_021f03f4[], target_021a0af8[], target_021a0b48[];
extern int target_021ee7a4[][2], target_021ee7a8[][2], target_021ee438[][2],
    target_021ee43c[][2], target_021eee3c[];
extern Display target_020c94f4;
extern Resource target_021a0a6c[];
int target_02007eb0(int);
void target_0200136c(void *), target_02007a58(void *, int, int),
    target_01ff87cc(void *, int, int), target_02008fac(void *, int, void *),
    target_0200906c(void *, int, int, int, int, void *, int, int);
}

extern "C" void ov023_021edba4_usa_ApplyStageBackgroundCue(u8 *s, int frame,
                                                           Cue *cues,
                                                           int count) {
  target_0200136c(target_021f03f4);
  for (int i = 0; i < count; i++) {
    Cue *c = cues + i;
    if (frame > c->frame)
      continue;
    int k0 = c->top;
    if (k0 < 0) {
      target_020c94f4.primary &= ~4;
      (*(int *)(s + 0x45004)) = -1;
    } else if ((*(int *)(s + 0x45004)) != k0) {
      target_02007a58(&target_021a0a6c[target_02007eb0(20)],
                      target_021eee3c[target_021ee7a4[k0][0]], 0);
      target_01ff87cc(s + 0x4232c + target_021ee7a8[k0][0] * 40, 22, 0);
      if (k0 == 9)
        target_0200906c(target_021a0af8, 0, 0, 64, 24, (s + 0x42fd4 + k0 * 20),
                        0, 0);
      else
        target_02008fac(target_021a0af8, 0, (s + 0x42fd4 + k0 * 20));
      target_020c94f4.primary |= 4;
      (*(int *)(s + 0x45004)) = k0;
    }
    int k1 = c->bottom;
    if (k1 < 0) {
      target_020c94f4.secondary &= ~4;
      (*(int *)(s + 0x45008)) = -1;
    } else if ((*(int *)(s + 0x45008)) != k1) {
      target_02007a58(&target_021a0a6c[target_02007eb0(36)],
                      target_021eee3c[target_021ee438[k1][0]], 0);
      target_01ff87cc(s + 0x4232c + target_021ee43c[k1][0] * 40, 38, 0);
      target_02008fac(target_021a0b48, 0, (s + 0x4318c + k1 * 20));
      target_020c94f4.secondary |= 4;
      (*(int *)(s + 0x45008)) = k1;
    }
    break;
  }
}
