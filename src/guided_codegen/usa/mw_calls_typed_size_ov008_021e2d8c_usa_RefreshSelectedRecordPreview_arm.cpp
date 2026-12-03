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

extern "C" void ov008_021e2d8c_usa_RefreshSelectedRecordPreview(u8 *s) {
  if (target_0202da58(s + 0x24c8 + target_021a2bec * 65536)) {
    switch (target_021a2c34) {
    case 0:
      target_02016854(s + 0x2fb44, s + 0x224d8 + target_021a2bec * 40, 39, 1);
      target_020169b0(s + 0x2fb44, 4, 4, 0, 1, 0, 0);
      target_0200910c(target_021a0b20, 3, 3, 26, 18, s + 0x225f0);
      break;
    case 1:
      break;
    case 2:
      break;
    }
  } else {
    switch (target_021a2c34) {
    case 0:
      target_02008e20(target_021a0b20, 0);
      target_02008e20(target_021a0b5c, 0);
      break;
    case 1:
      break;
    case 2:
      break;
    }
  }
}
