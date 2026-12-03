typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[];
void target_020123a0(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    target_0200ea20(u8 *, int);
u8 *target_0200c3cc(u8 *, int);
}
struct Layout {
  short id, x, y, unused, frame;
  u8 pad[54];
};
struct ObjAttr {
  unsigned short low : 10, priority : 2, high : 4;
};
extern "C" {
extern const Layout target_021e2110[];
extern u8 target_021a0ad0[], target_021a0ae4[];
extern int target_020c94f4[];
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_0200d814(u8 *), target_021e0834(u8 *, short, short),
    target_0200aa2c(u8 *, int);
}

extern "C" void ov000_021e1948_usa_ScrollIntroBackgroundRows(u8 *s) {
  u8 *banks = target_021a0ad0;
  int scroll = *(int *)(s + 0x9820) >> 12;
  int rows = scroll / 8;
  int pos = (-scroll) % 8 + 8;
  target_020c94f4[46] = pos;
  target_020c94f4[48] = pos;
  target_0200906c(target_021a0ae4, 0, 0, 32, rows + 1, s + 0x2ba0, 0,
                  24 - rows);
  target_0200906c(banks, 0, 0, 32, rows + 1, s + 0x2bb4, 0, 24 - rows);
  for (unsigned i = rows + 1; i < 25; ++i) {
    target_0200906c(banks + 20, 0, i, 32, 1, s + 0x2ba0, 0, 25);
    target_0200906c(banks, 0, i, 32, 1, s + 0x2bb4, 0, 25);
  }
}
