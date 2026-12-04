typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021f098c[];
extern int target_020c0b70;
int target_02007eb0(int), target_020b3f68(int, int);
void target_02007b0c(void *, void *, int), target_021ef5d0(void *),
    target_0200ea20(void *, int), target_0200aa6c(void *, int),
    target_0200d814(void *),
    target_0200d75c(void *, unsigned short, short, short, short, int);
}
typedef unsigned short u16;
extern "C" {
void target_0200aa2c(void *, int),
    target_0200d7bc(void *, u16, int, int, int, int, int, int),
    target_021ef734(void *), target_02005bb0(void *, int),
    target_02005b84(void *, int);
}
extern "C" {
extern u16 *target_021a2c6c;
extern u8 target_021a0ae4[], target_021a0b34[], target_021f0a4c[];
void target_0200906c(void *, int, int, int, int, void *, int, int),
    target_020118bc(void *, int, int, int), target_02010eb0(void *, void *),
    target_0200a90c(void *);
}

extern "C" void ov025_021eeacc_usa_StartScoreDisplayTracks(u8 *scene) {
  int offset;
  int i;
  int n;
  u16 score;
  u16 value;
  u8 *row;
  u8 *digits;

  (*(int *)(scene + 0x44FDC)) = 0;
  target_02007b0c((void *)((0xC * target_02007eb0(0x14)) + target_021a0a6c),
                  target_021f098c, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x24)) + target_021a0a6c),
                  target_021f098c, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x18)) + target_021a0a6c),
                  target_021f0a4c, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x28)) + target_021a0a6c),
                  target_021f0a4c, 0);
  target_0200906c(target_021a0ae4, 0, 0, 0x40U, 0x18U, scene + 0x42380, 0, 0);
  target_0200906c(target_021a0b34, 0, 0, 0x40U, 0x18U, scene + 0x423E4, 0, 0);
  (*(short *)(scene + 0x42EE0)) = 0;
  (*(short *)(scene + 0x42EE2)) = 0;
  target_0200d814(scene + 0x42EF0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0, target_020c0b70), -1,
                  -0x20, -0x20, 0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x1590, target_020c0b70),
                  1, -0x16, 0x7F, 1);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x27D8, target_020c0b70),
                  1, 0x70, 0x7F, 1);
  target_0200d7bc(scene + 0x42EF0,
                  (u16)target_020b3f68(0x2850, target_020c0b70), 2, 0x6E, 0x7D,
                  4U, 1U, 0x117);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x2EE0, target_020c0b70),
                  2, 0x73, 0x45, 4);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x3138, target_020c0b70),
                  2, 0x73, 0x45, 2);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x35E8, target_020c0b70),
                  2, 0x78, 0x7D, 2);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x3660, target_020c0b70),
                  4, 0x78, 0x7D, 2);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x3F48, target_020c0b70),
                  4, 0x78, 0x7D, 2);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x3FC0, target_020c0b70),
                  5, 0x78, 0x7D, 2);
  (*(u8 *)(scene + 0x42EF8)) = (u8)((*(u8 *)(scene + 0x42EF8)) & ~2);
  target_0200ea20(scene + 0x42ECC, 1);
  (*(short *)(scene + 0x434A0)) = 0;
  (*(short *)(scene + 0x434A2)) = 0;
  target_0200d814(scene + 0x434B0);
  target_0200d75c((scene + 0x434B0), target_020b3f68(0, target_020c0b70), 0,
                  -0x16, 0x7D, 4);
  target_0200d75c((scene + 0x434B0), target_020b3f68(0xE10, target_020c0b70), 0,
                  0x78, 0x7D, 0);
  target_0200d75c((scene + 0x434B0), target_020b3f68(0x3660, target_020c0b70),
                  -1, -0x20, -0x20, 0);
  (*(u8 *)(scene + 0x434B8)) = (u8)((*(u8 *)(scene + 0x434B8)) & ~2);
  target_0200ea20(scene + 0x4348C, 1);
  target_0200d814(scene + 0x43900);
  target_0200aa2c(scene + 0x439A4, 0x11);
  (*(short *)(scene + 0x438F0)) = 0x80;
  (*(short *)(scene + 0x438F2)) = 0x3C;
  target_0200a90c(scene + 0x439A4);
  target_0200ea20(scene + 0x438DC, 1);
  n = 0;
  if (target_021a2c6c != 0) {
    value = *target_021a2c6c;
  } else {
    value = 0;
  }
  score = value;
  digits = scene + 0x43E9C;
  do {
    offset = n * 0x170;
    target_020118bc(digits + offset, (*(int *)(scene + 0x422F4)),
                    (*(int *)(scene + 0x422F8)), 0);
    row = scene + offset;
    (*(short *)(row + 0x44008)) = 0x18;
    (*(short *)(row + 0x43EB0)) = (short)((n * 8) + 0x8E);
    (*(short *)(row + 0x43EB2)) = 0x5C;
    target_0200ea20(digits + offset, 1);
    n += 1;
  } while (n < 3);
  target_0200aa2c(scene + 0x43f64, (short)(score / 100 % 10 + 22));
  target_0200aa2c(scene + 0x440d4, (short)(score / 10 % 10 + 22));
  target_0200aa2c(scene + 0x44244, (short)(score % 10 + 22));
  target_0200d814(scene + 0x43D50);
  target_0200aa2c(scene + 0x43DF4, 0x15);
  (*(short *)(scene + 0x43D40)) = 0x200;
  (*(short *)(scene + 0x43D42)) = 0x63;
  target_0200ea20(scene + 0x43D2C, 1);
  target_020118bc(scene + 0x42D5C, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x42EC8)) = 0x28;
  target_0200aa2c(scene + 0x42E24, 0x21);
  (*(short *)(scene + 0x42D70)) = 0x78;
  (*(short *)(scene + 0x42D72)) = 0x14;
  target_0200ea20(scene + 0x42D5C, 1);
  target_020118bc(scene + 0x43A4C, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x43BB8)) = 0x28;
  target_0200aa2c(scene + 0x43B14, 0x16);
  (*(short *)(scene + 0x43A60)) = 0x30;
  (*(short *)(scene + 0x43A62)) = 0x14;
  target_0200ea20(scene + 0x43A4C, 1);
  target_020118bc(scene + 0x43BBC, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x43D28)) = 0x28;
  target_0200aa2c(scene + 0x43C84, 0x17);
  (*(short *)(scene + 0x43BD0)) = 0x60;
  (*(short *)(scene + 0x43BD2)) = 0x15;
  target_0200ea20(scene + 0x43BBC, 1);
  target_02010eb0(scene + 0x262c, scene + 0x438dc);
  target_02010eb0(scene + 0x262c, scene + 0x42ecc);
  target_02010eb0(scene + 0x262c, scene + 0x4348c);
  target_02010eb0(scene + 0x262c, scene + 0x43d2c);
  i = 0;
  do {
    target_02010eb0(scene + 0x262c, scene + 0x43e9c + i * 368);
    i += 1;
  } while (i < 3);
  target_02010eb0(scene + 0x262c, scene + 0x42d5c);
  target_02010eb0(scene + 0x262c, scene + 0x43a4c);
  target_02010eb0(scene + 0x262c, scene + 0x43bbc);
  (*(signed char *)(scene + 0x44FE1)) = 1;
  (*(signed char *)(scene + 0x44FF8)) = 0;
  target_02005bb0(scene + 0x411c8, 16);
  target_02005b84((scene + 0x411C8), 0x1EE);
}