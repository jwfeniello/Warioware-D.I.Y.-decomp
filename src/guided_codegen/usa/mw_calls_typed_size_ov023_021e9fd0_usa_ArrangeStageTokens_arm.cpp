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

extern "C" void ov023_021e9fd0_usa_ArrangeStageTokens(u8 *s) {
  for (int i = 0; i < 3; i++)
    target_0200ea20(&((Widget *)(s + 0x43344))[i], 1);
  for (int i = 0; i < 4; i++) {
    Widget *w = &((Widget *)(s + 0x43794))[i];
    w->speed = (target_020c0b70 << 12) / 120;
    target_0200ea20(w, 0);
  }
  for (int i = 0; i < target_021a2c44; i++) {
    Widget *w = &((Widget *)(s + 0x43794))[i];
    target_0200ea20(w, 1);
    if (i < *(int *)(s + 0x411f4))
      target_0200aa2c(w->image, 11);
    target_021e920c(w, i * 48 + (128 - ((target_021a2c44 - 1) * 48) / 2), 94);
  }
  *(int *)(s + 0x44f90) = (target_020c0b70 << 12) / 120;
  target_0200ea20(s + 0x44e94, 1);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  target_0200aa2c(s + 0x44f5c, 10);
  target_0200ea20(s + 0x44d24, 0);
  for (int i = 0; i < 3; i++)
    target_0200ea20(&((Widget *)(s + 0x448d4))[i], 0);
  target_02005bb0(s + 0x411c8, 1);
  target_02005b84(s + 0x411c8, 482);
  target_021e41c4(s);
  *(int *)(target_020c94f4 + 104) = 1;
  *(int *)(target_020c94f4 + 108) = 1;
  *(int *)(target_020c94f4 + 400) = 1;
  *(int *)(target_020c94f4 + 404) = 1;
}
