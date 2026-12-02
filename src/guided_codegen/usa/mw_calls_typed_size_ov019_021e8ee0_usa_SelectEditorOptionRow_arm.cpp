typedef unsigned char u8;
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
struct Point {
  int x, y;
};
extern "C" {
extern u8 target_0220b5e0[];
int target_02206698(u8 *, u8 *), target_02206510(u8 *, int, int, int);
void target_0200f144(u8 *, u8 *, int, int), target_021ffb18(u8 *, int),
    target_022061a0(u8 *), target_021f944c(u8 *), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int), target_02039d3c(u8 *);
}

extern "C" void ov019_021e8ee0_usa_SelectEditorOptionRow(u8 *s, u8 *w) {
  if (*(int *)(s + 0x2b730) == 67) {
    if (target_02206698(s, w))
      return;
  } else if (target_02206510(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                             *(int *)(s + 0x2b808)))
    return;
  if (*(int *)(s + 0x2b810) == w[0xbc])
    return;
  *(int *)(s + 0x2b810) = w[0xbc];
  target_0200f144(s + 0x17f00, w, 8, 4);
  int last = 0;
  for (int i = 0; i < 4; i++)
    if (((Flags *)(s + i * 0x170 + 0x17960))->shown)
      last = i + 1;
  target_021ffb18(s, last);
  switch (*(int *)(s + 0x2b730)) {
  case 37:
    target_022061a0(s);
    break;
  case 24:
  case 56:
  case 67: {
    target_021f944c(s);
    *(int *)(s + 0xf7f4) = 0;
    target_0200ea20(s + 0xf7e8, 0);
    Point p = *(Point *)(target_0220b5e0 + 0x308);
    p.y -= 112;
    *(int *)(s + 0xf844) = p.x;
    *(int *)(s + 0xf848) = p.y;
    break;
  }
  }
  target_02005ba4(s + 0x29d8, 14);
  target_02039d3c(s);
}
