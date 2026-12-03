typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
struct Motion {
  int x, y, dx, dy;
};
extern "C" {
extern int target_021a2c44, target_020c0b70;
extern u8 target_020c94f4[], target_021ee920[], target_021ee5e8[];
void target_0200ea20(void *, int), target_0200aa2c(void *, short),
    target_0200aa6c(void *, int), target_021e920c(Widget *, short, short),
    target_02005bb0(u8 *, int), target_02005b84(u8 *, int),
    target_021e41c4(u8 *), target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_02005ba4(u8 *, int),
    target_021e42ec(u8 *, u8 *);
}
extern "C" {
extern int target_021ee0a4[], target_021ee08c[], target_021ee098[];
}
extern "C" {
extern u8 target_021ee330[], target_021ee3b4[];
void target_0200d814(void *),
    target_0200d75c(void *, unsigned short, int, int, int, int);
int target_020b3f68(int, int);
}

extern "C" void ov023_021ec55c_usa_StartStageGroupEntrance(u8 *s) {
  target_0200ea20(s + 0x2704, 1);
  (*(short *)(s + 0x44EA8)) = 0xB1;
  (*(short *)(s + 0x44EAA)) = 0x89;
  target_0200aa2c(s + 0x44F5C, 0xA);
  target_0200ea20(s + 0x44E94, 1);
  target_0200aa2c(s + 0x44DEC, 0);
  (*(short *)(s + 0x44D38)) = 0x7B;
  (*(short *)(s + 0x44D3A)) = 0x46;
  (*(short *)(s + 0x44328)) = 0;
  (*(short *)(s + 0x4432A)) = 0;
  target_0200ea20(s + 0x44314, 1);
  target_0200d814(s + 0x44338);
  target_0200d75c((s + 0x44338), target_020b3f68(0, target_020c0b70), -1, -0x40,
                  -0x40, 0);
  target_0200d75c((s + 0x44338), target_020b3f68(0x1C20, target_020c0b70), 0x16,
                  0x118, 0x64, 1);
  target_0200d75c((s + 0x44338), target_020b3f68(0x2328, target_020c0b70), 0x16,
                  0xDD, 0x70, 1);
  s[0x44340] &= ~2;
  (*(short *)(s + 0x44498)) = 0;
  (*(short *)(s + 0x4449A)) = 0;
  target_0200ea20(s + 0x44484, 1);
  target_0200d814(s + 0x444A8);
  target_0200d75c((s + 0x444A8), target_020b3f68(0, target_020c0b70), -1, -0x40,
                  -0x40, 0);
  target_0200d75c((s + 0x444A8), target_020b3f68(0x1C20, target_020c0b70), 0x17,
                  -0x20, 0x10, 1);
  target_0200d75c((s + 0x444A8), target_020b3f68(0x2328, target_020c0b70), 0x17,
                  0x29, 0x2B, 1);
  s[0x444B0] &= ~2;
  (*(short *)(s + 0x44608)) = 0;
  (*(short *)(s + 0x4460A)) = 0;
  target_0200ea20(s + 0x445F4, 1);
  target_0200d814(s + 0x44618);
  target_0200d75c((s + 0x44618), target_020b3f68(0, target_020c0b70), -1, -0x40,
                  -0x40, 0);
  target_0200d75c((s + 0x44618), target_020b3f68(0x1C20, target_020c0b70), 0x18,
                  -0x1E, 0xB4, 1);
  target_0200d75c((s + 0x44618), target_020b3f68(0x2328, target_020c0b70), 0x18,
                  0x2B, 0x8C, 1);
  s[0x44620] &= ~2;
  (*(short *)(s + 0x44778)) = 0;
  (*(short *)(s + 0x4477A)) = 0;
  target_0200ea20(s + 0x44764, 1);
  target_0200d814(s + 0x44788);
  target_0200d75c((s + 0x44788), target_020b3f68(0, target_020c0b70), -1, -0x40,
                  -0x40, 0);
  target_0200d75c((s + 0x44788), target_020b3f68(0x1C20, target_020c0b70), 0x11,
                  0x118, 0x80, 1);
  target_0200d75c((s + 0x44788), target_020b3f68(0x2328, target_020c0b70), 0x11,
                  0x87, 0x6F, 1);
  s[0x44790] &= ~2;
  (*(short *)(s + 0x448D0)) = 0x28;
  (*(short *)(s + 0x43D68)) = 0;
  (*(short *)(s + 0x43D6A)) = 0;
  target_0200ea20(s + 0x43D54, 1);
  target_0200d814(s + 0x43D78);
  target_0200d75c((s + 0x43D78), target_020b3f68(0, target_020c0b70), 8, -0x40,
                  -0x40, 0);
  target_0200d75c((s + 0x43D78), target_020b3f68(0x3CF0, target_020c0b70), 8,
                  0x7B, 0xF0, 1);
  target_0200d75c((s + 0x43D78), target_020b3f68(0x4650, target_020c0b70), 8,
                  0x7B, 0x61, 1);
  s[0x43D80] &= ~2;
  target_02005b84((s + 0x411C8), 0x1E5);
}
