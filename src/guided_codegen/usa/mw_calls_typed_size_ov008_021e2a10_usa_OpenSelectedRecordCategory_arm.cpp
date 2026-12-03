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
extern "C" {
extern u8 target_021a2760[];
void target_021e2bc4(u8 *, void *, u8 *), target_02011960(void *, int, int),
    target_0200ea20(u8 *, int);
u8 *target_0200c3cc(u8 *, int);
}
extern "C" {
extern int target_021a2b94, target_021a2c60, target_021a2b98;
extern u8 target_020c0b55, target_021a2b67, target_020c0b56, target_021a2b68;
void target_02002298(u8 *, int);
}

extern "C" void ov008_021e2a10_usa_OpenSelectedRecordCategory(u8 *s) {
  target_02002298(*(u8 **)(s + 16), 4);
  target_021a2b94 = target_021a2c34;
  target_021a2c60 = 2;
  target_020c0b55 = 1;
  target_021a2b67 = 0;
  target_020c0b56 = 1;
  switch (target_021a2c34) {
  case 0:
    target_021a2b98 = 0;
    target_021a2b68 = 0;
    break;
  case 1:
    target_021a2b98 = 4;
    target_021a2b68 = 1;
    break;
  case 2:
    target_021a2b98 = 6;
    target_021a2b68 = 0;
    break;
  }
}
