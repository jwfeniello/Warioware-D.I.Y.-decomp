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

extern "C" void ov000_021e15a0_usa_InitializeIntroSpriteLayout(u8 *s) {
  target_0200ea20(s + 0x2be8, 1);
  *(short *)(s + 0x2bfc) = 0;
  *(short *)(s + 0x2bfe) = 0;
  for (int i = 0; i < 36; ++i) {
    u8 *w = s + 0x2cc0 + i * 368;
    *(short *)(w + 56) = 0;
    *(short *)(w + 58) = 0;
    target_0200d814(w + 36);
    target_021e0834(w, target_021e2110[i].x, target_021e2110[i].y);
    target_0200aa2c(w + 200, target_021e2110[i].frame);
    target_0200ea20(w, 0);
  }
  ((ObjAttr *)(s + 11812))->priority = 3;
  ((ObjAttr *)(s + 22484))->priority = 2;
  ((ObjAttr *)(s + 21748))->priority = 2;
  ((ObjAttr *)(s + 22852))->priority = 2;
  ((ObjAttr *)(s + 23220))->priority = 2;
  ((ObjAttr *)(s + 23588))->priority = 2;
  target_0200ea20(s + 0x9644, 0);
  target_0200ea20(s + 0x9720, 0);
}
