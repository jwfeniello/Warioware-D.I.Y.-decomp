typedef unsigned char u8;
struct Widget {
  u8 bytes[368];
};
extern "C" {
void target_0200ea20(u8 *, int), target_021e2d30(u8 *, u8 *);
}

extern "C" void ov016_021e1f44_usa_ShowNextWidgetPair(u8 *s) {
  int i = *(int *)(s + 0xc6e0) * 2;
  u8 *first = ((Widget *)(s + 0x7358))[i].bytes;
  target_0200ea20(first, 1);
  u8 *second = ((Widget *)(s + 0x7358))[i + 1].bytes;
  target_0200ea20(second, 1);
  target_021e2d30(s, first);
  target_021e2d30(s, second);
  *(int *)(s + 0xc6e0) = (*(int *)(s + 0xc6e0) + 1) % 8;
}
