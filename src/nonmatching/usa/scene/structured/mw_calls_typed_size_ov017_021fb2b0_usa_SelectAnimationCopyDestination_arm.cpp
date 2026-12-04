typedef unsigned char u8;
struct Widget {
  u8 pad[356];
  unsigned short low : 12, palette : 4;
  u8 rest[10];
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64;
int target_02031458(u8 *, int, int);
u8 target_02030fec(u8 *, int);
void target_0200f144(u8 *, Widget *, int, int), target_021fdba8(u8 *),
    target_021fdd2c(u8 *, int, int, int), target_021ff4e0(u8 *, int),
    target_021fe188(u8 *), target_021ff044(u8 *, int, int, int),
    target_021ff0c4(u8 *, int, int, int, int), target_0200ea20(u8 *, int);
}

extern "C" void ov017_021fb2b0_usa_SelectAnimationCopyDestination(u8 *s) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int i = 0;
  s[88] &= ~128;
  (*(int *)(s + 0xfbc4)) = *(int *)(s + 0xfbd0);
  for (; i < 4; i++) {
    if (target_02031458(*owner, target_021a2ba4, i)) {
      for (int j = 0; j < 4; j++)
        ((Widget *)(s + 0x3688))[j + i * 4].palette = 2;
      ((Widget *)(s + 0x3688))[i + 24].palette = 2;
      ((Widget *)(s + 0x3688))[i + 20].palette = 2;
    }
  }
  for (int j = 0; j < 4; j++)
    ((Widget *)(s + 0x3688))[j + (*(int *)(s + 0xfbc4)) * 4].palette = 1;
  ((Widget *)(s + 0x3688))[(*(int *)(s + 0xfbc4)) + 24].palette = 1;
  ((Widget *)(s + 0x3688))[(*(int *)(s + 0xfbc4)) + 20].palette = 1;
  *(int *)(s + 0xfbd0) = 0;
  while (*(int *)(s + 0xfbd0) < 4) {
    if (!target_02031458(*owner, target_021a2ba4, *(int *)(s + 0xfbd0)))
      break;
    ++(*(int *)(s + 0xfbd0));
  }
  target_0200f144(s + 0x65f8,
                  &((Widget *)(s + 0x3688))[*(int *)(s + 0xfbd0) + 20], 8, 4);
  target_021fdba8(s);
  int size = target_02030fec(*owner, target_021a2c64);
  *(int *)(s + 0xfbd4) = target_021a2c64;
  target_021fdd2c(s, size, 0, 0);
  target_021ff4e0(s, size);
  target_021fe188(s);
  target_021ff044(s, 0, 1, 1);
  target_021ff0c4(s, 0, 1, 1, 0);
  target_0200ea20(s + 0x2ba0, 0);
  s[0x2bcc] &= ~1;
}