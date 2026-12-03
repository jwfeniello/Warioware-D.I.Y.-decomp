typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021eb480[];
extern u8 target_021f0db8[], target_021a0a6c[], target_021f0e5c[],
    target_021f0e84[], target_021a0ad0[], target_021a2b73, target_021a2b5d,
    target_021a2d24[], target_021cad24[];
void target_0200136c(u8 *), target_0203b2e8(u8 *),
    target_02007a58(u8 *, u8 *, int), target_020088e0(int, u8 *, int, int),
    target_02008fac(u8 *, int, u8 *), target_020116a4(u8 *, int),
    target_0200ea20(u8 *, int), target_021e27e0(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_0202c25c(u8 *),
    target_021e4cbc(u8 *, int);
int target_02007eb0(int), target_0202a4b4(u8 *, int, int);
}
extern "C" {
extern u8 target_020c97d8[], target_021a5d24[], target_021a4d24[];
extern short target_021a2b76;
extern int target_021a2c24;
void target_02002298(u8 *, int), target_0202be60(u8 *, u8 *, int, int, int),
    target_02005ba4(u8 *, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_0200f144(u8 *, u8 *, int, int), target_021e5a4c(u8 *, int, int),
    target_0202a434(u8 *, int, int, int), target_021e4764(u8 *, int);
short target_021ea560(u8 *, int), target_021ea4b8(u8 *, int),
    target_021e7c00(u8 *);
}
extern "C" {
void target_021de738(u8 *, int, int, int, int, int, int, int, int, int, int,
                     int, int, int),
    target_021deb3c(u8 *, int, u8 *, int, int, int);
extern int target_021ea77c[];
}
extern "C" {
void target_021e4eb4(u8 *, u8 *, int, int, int),
    target_01ff84c8(u8 *, int, int, int, int, u8 *, int, int),
    target_01ff87fc(u8 *, int, int, int, int);
extern const u8 target_021ea6cc[];
}
extern "C" {
extern u8 target_021a2b71;
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_021de8ec(u8 *, int, int, int, int, int, int, int);
}

extern "C" void ov004_021e5214_usa_DrawMenuRecordListRows(u8 *s, int first) {
  *(int *)(s + 0x2b4c) = 3;
  u8 mode = target_021a2b71;
  int last = 0;
  switch (mode) {
  case 2:
    last = s[0x2b3a] - 1;
    break;
  case 0:
    last = s[0x2b38] - 1;
    break;
  case 1:
    last = s[0x2b39] - 1;
    break;
  }
  *(short *)(s + 0x2b40) = last - first;
  for (int row = -1; row <= 4; ++row) {
    if (*(short *)(s + 0x2b40) >= row) {
      unsigned height = (unsigned)(*(unsigned short *)(s + 0x2dc4)) >> 1;
      target_0200906c(target_021a0ad0, 0, (row + 1) * height,
                      *(unsigned short *)(s + 0x2dc2), height, s + 0x2db8, 0,
                      0);
      if (row >= 0 && row < 4) {
        target_0200ea20(s + 0x1a5d0 + (row + 6) * 368, 1);
        target_021e4eb4(s, s + 0x1a5d0 + (row + 1) * 368, first + row + 1, 0,
                        1);
        switch (mode) {
        case 0:
          target_021de8ec(s + 0x3160, 20, (u8)row,
                          ((int *)(s + 9440))[first + row], 8, 4, 6,
                          row * 4 + 5);
          break;
        case 1:
          target_021de8ec(s + 0x3160, 20, (u8)row,
                          ((int *)(s + 9464))[first + row], 8, 4, 6,
                          row * 4 + 5);
          break;
        case 2:
          target_021de8ec(s + 0x3160, 20, (u8)row,
                          ((int *)(s + 9496))[first + row], 8, 4, 6,
                          row * 4 + 5);
          break;
        }
      }
    } else {
      unsigned height = (unsigned)(*(unsigned short *)(s + 0x2dc4)) >> 1;
      target_0200906c(target_021a0ad0, 0, (row + 1) * height,
                      *(unsigned short *)(s + 0x2dc2), height, s + 0x2db8, 0,
                      height);
      if (row >= 0 && row < 4) {
        target_0200ea20(s + 0x1a5d0 + (row + 6) * 368, 0);
        target_021e4eb4(s, s + 0x1a5d0 + (row + 1) * 368, first + row + 1, 0,
                        0);
      }
    }
  }
}
