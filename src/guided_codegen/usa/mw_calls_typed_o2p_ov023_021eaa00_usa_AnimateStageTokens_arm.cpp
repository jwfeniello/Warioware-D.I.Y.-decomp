typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
struct Motion {
  int x, y, dx, dy;
};
extern "C" {
extern int target_021a2c44, target_020c0b70;
extern u8 target_020c94f4[], target_021ee920[], target_021ee5e8[];
void target_0200ea20(void *, int), target_0200aa2c(void *, short),
    target_0200aa6c(void *, int), target_021e920c(Widget *, short, short),
    target_02005bb0(u8 *, int), target_02005b84(u8 *, int),
    target_021e41c4(u8 *), target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_02005ba4(u8 *, int),
    target_021e42ec(u8 *, u8 *);
}
struct Layout {
  u8 padding[0x45020];
  Motion motion[3];
};
struct Widgets {
  u8 padding[0x448d4];
  Widget tokens[3];
};
static inline void position(Widget *w, short x, short y) {
  w->x = x;
  w->y = y;
}

extern "C" void ov023_021eaa00_usa_AnimateStageTokens(u8 *s, int timer) {
  int t = timer >> 12;
  target_021ed7c4(s, t, target_021ee920, 19);
  target_021ed69c(s, t, target_021ee5e8, 12);
  if (t > 30) {
    int i = 0;
    do {
      u8 *m = s + i * 16, *z = s + i * 368;
      Layout *r = (Layout *)s;
      Widgets *w = (Widgets *)s;
      (*(int *)(m + 0x45020)) += (*(int *)(m + 0x45028));
      (*(int *)(m + 0x45024)) += (*(int *)(m + 0x4502c));
      position(&w->tokens[i], (*(int *)(m + 0x45020)) >> 12,
               (*(int *)(m + 0x45024)) >> 12);
      ++i;
    } while (i < 3);
    if (!s[0x46068]) {
      target_02005ba4(s + 0x46060, 291);
      target_021e42ec(s, s + 0x46060);
      s[0x46068] = 1;
    }
  }
  if (t > 34) {
    *(short *)(s + 0x44ea8) = 177;
    *(short *)(s + 0x44eaa) = 137;
    target_0200aa6c(s + 0x44f5c, 11);
  }
}
