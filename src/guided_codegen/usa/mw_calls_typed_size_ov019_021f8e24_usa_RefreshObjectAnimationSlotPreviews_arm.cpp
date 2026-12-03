typedef unsigned char u8;
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern u8 *target_021cb850, target_021cad24[];
int target_0203099c(u8 *, int, int);
void target_02032f98(u8 *, u8 *, int, int, int), target_0200d480(u8 *),
    target_0200ef78(u8 *, u8 *), target_0200ea20(u8 *, int),
    target_021f1740(u8 *), target_021f1790(u8 *, int, int),
    target_02011960(u8 *, int, int), target_01ff81c4(int *),
    target_01ff82f0(int *, int, int), target_01ff8398(int *, int),
    target_021f1960(u8 *, int *, int, int, u8 *), target_01ff81fc(int *);
}

extern "C" void ov019_021f8e24_usa_RefreshObjectAnimationSlotPreviews(u8 *s) {
  for (int i = 0; i < 4; ++i) {
    u8 **save = &target_021cb850;
    if (target_0203099c(*save, *(int *)(s + 0x2b814), i)) {
      target_02032f98(s + 0xeae8, *save, *(int *)(s + 0x2b814), i, 0);
      *(int *)(s + 0xebdc) = -1;
      *(int *)(s + 0xebd8) = 1;
      *(int *)(s + 0xebe0) = 0;
      s[0xebd4] = 0;
      break;
    }
  }
  target_0200d480(s + 0xdb3c);
  target_0200d480(s + 0xdcac);
  target_0200ef78(
      s + 0xe698,
      ((Widget *)(s + 0xd9a8))[5 + *(unsigned *)(s + 0xebcc)].bytes);
  target_0200d480(s + 0xe82c);
  target_0200ea20(s + 0xe808, 0);
  target_021f1740(s);
  target_021f1790(s, *(int *)(s + 0x2b814), *(int *)(s + 0xebcc));
  for (int i = 0; i < 4; ++i) {
    u8 *w = ((Widget *)(s + 0xd9a8))[i + 5].bytes;
    target_02011960(w, 0, 0);
    if (target_0203099c(*(u8 **)(target_021cad24 + 0xb2c),
                        *(int *)(s + 0x2b814), i)) {
      target_02011960(w, 1, 0);
      int image[10];
      target_01ff81c4(image);
      target_01ff82f0(image, 4, 4);
      target_01ff8398(image, 0);
      target_021f1960(s, image, *(int *)(s + 0x2b814), i, w);
      target_01ff81fc(image);
    }
  }
}
