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
extern const u8 target_021ea6dc[];
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_021e4eb4(u8 *, u8 *, int, int, int);
}
struct Flag {
  u8 on : 1;
};
struct Bank {
  u8 data[20];
};

extern "C" void ov004_021e5d04_usa_DrawMenuRecordPage(u8 *s, short slot,
                                                      short page) {
  u8 *banks = target_021a0ad0;
  target_021e4eb4(s, s + 0x23140, s[0x2b71] + 1, 0, 1);
  if (page % 2 == 0) {
    if (page == 0)
      target_0200906c((u8 *)banks, 0, 0, 32, 24, s + 12424, 0, 0);
    else if (page == target_021ea6dc[slot] - 1)
      target_0200906c((u8 *)banks, 0, 0, 32, 24, s + 12464, 0, 0);
    else
      target_0200906c((u8 *)banks, 0, 0, 32, 24, s + 12444, 0, 0);
    target_021de738(s + 0x3160, 22, 32, ((int (*)[5])(s + 0x27b8))[slot][page],
                    2, 3, 28, 16, 12, 2, 0, 1, 0, 1);
  } else {
    if (page == target_021ea6dc[slot] - 1)
      target_0200906c((u8 *)banks, 32, 0, 32, 24, s + 12464, 0, 0);
    else
      target_0200906c((u8 *)banks, 32, 0, 32, 24, s + 12444, 0, 0);
    target_021de738(s + 0x3160, 22, 480, ((int (*)[5])(s + 0x27b8))[slot][page],
                    34, 3, 28, 16, 12, 2, 0, 1, 1, 1);
  }
  if (s[0x2b71] >= target_021ea6dc[target_021a2b76] - 1) {
    ((Flag *)(s + 0x2389c))->on = 1;
    ((Flag *)(s + 0x2372c))->on = 0;
  } else {
    ((Flag *)(s + 0x2389c))->on = 0;
    ((Flag *)(s + 0x2372c))->on = 1;
  }
  if (s[0x2b71] == 0)
    ((Flag *)(s + 0x235bc))->on = 0;
  else
    ((Flag *)(s + 0x235bc))->on = 1;
}
