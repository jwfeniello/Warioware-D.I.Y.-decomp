typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" {
extern int target_021a2bec, target_021a2c34, target_021a2bf0;
extern u8 target_021a0b20[], target_021a0b5c[];
int target_0202da58(u8 *);
void target_02016854(u8 *, u8 *, int, int),
    target_020169b0(u8 *, int, int, int, int, int, int),
    target_0200910c(u8 *, int, int, int, int, u8 *), target_02008e20(u8 *, int),
    target_0200f144(void *, void *, int, int), target_0200d814(u8 *),
    target_0200e560(void *, int, int), target_0200d840(u8 *, int),
    target_0200ee2c(u8 *, int);
}

extern "C" void ov008_021e3118_usa_FocusSelectedRecordSlot(u8 *s) {
  target_0200f144(s + 0x24e54, &((Widget *)(s + 0x24b74))[target_021a2bec], 8,
                  4);
  s[0x24e80] &= ~1;
  for (int i = 0; i < 2; i++) {
    Widget *w = &((Widget *)(s + 0x24b74))[i + 3];
    target_0200d814(w->data + 36);
    target_0200e560(w, 0, 0);
  }
  target_0200d840(((Widget *)(s + 0x24b74))[target_021a2bec + 3].data + 36, 3);
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  target_0200ee2c(s + 0x2464c, 0);
}
