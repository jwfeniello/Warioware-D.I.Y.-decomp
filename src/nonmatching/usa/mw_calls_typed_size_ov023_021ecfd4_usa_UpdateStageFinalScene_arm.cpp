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
extern "C" {
extern u8 target_021f03f4[], target_021a0af8[], target_021eeb1c[],
    target_021ee264[], target_021a0a6c[], target_021f0420[], target_021a0b70[],
    target_021f0430[];
void target_0200136c(void *), target_02008ddc(void *, int, int),
    target_021edba4(void *, int, void *, int),
    target_021ed9a8(void *, int, void *, int),
    target_02007a58(void *, void *, int),
    target_0200b0d8(void *, int, void *, int, int),
    target_020118bc(void *, int, int, int), target_02010eb0(void *, void *);
int target_02007eb0(int);
}
extern "C" {
extern u8 target_021ee0b0[], target_021ee854[], target_021f0d50[],
    target_02215d3c[], target_021ee4c8[], target_021ee708[];
void target_021edde4(void *, int, void *, int),
    target_02007b0c(void *, void *, int),
    target_0200b1c0(void *, int, void *, int, int);
}

struct EndingPosition {
  short x, y;
};
struct EndingWidget {
  u8 data[368];
};

extern "C" int ov023_021ecfd4_usa_UpdateStageFinalScene(u8 *s, int arg1) {
  int phase;
  int elapsed;
  int frame;
  int brightness;
  int i;

  frame = arg1 >> 0xC;
  brightness = 0;
  if (((*(u8 *)(s + 0x4501C)) == 0) && (frame >= 0x10)) {
    target_02005bb0(s + 0x411c8, 16);
    target_02005b84((s + 0x411C8), 0x1E7);
    (*(u8 *)(s + 0x4501C)) = 1U;
  }
  if (((*(u8 *)(s + 0x46068)) == 0) && (frame >= 0x88)) {
    target_02005ba4(s + 0x46060, 294);
    (*(u8 *)(s + 0x46068)) = 1U;
  }
  phase = (*(int *)(s + 0x45018));
  switch (phase) {
  case 0:
    brightness = (0 - frame) * 2;
    if (frame >= 8) {
      (*(int *)(s + 0x45018)) = 1;
      i = 0;
      do {
        target_0200ea20((void *)((i * 0x170) + (s + 0x44314)), 0);
        i += 1;
      } while (i < 4);
      target_0200ea20(s + 0x44E94, 0);
      target_0200ea20(s + 0x44D24, 0);
      target_0200136c(target_021f03f4);
      target_02007a58((0xC * target_02007eb0(0x18)) + target_021a0a6c,
                      target_021f0420, 0);
      target_02007a58((0xC * target_02007eb0(0x28)) + target_021a0a6c,
                      target_021f0420, 0);
      target_0200b0d8(target_021a0b70, 0x10, target_021f0430, 0, 1U);
      target_0200b0d8(target_021a0b70, 0x20, target_021f0430, 0, 1U);
      target_0200aa2c(s + 0x45288, 0x10);
      (*(short *)(s + 0x451D4)) = 0x57;
      (*(short *)(s + 0x451D6)) = 0x37;
      target_0200ea20(s + 0x451C0, 1);
      target_0200aa2c(s + 0x453F8, 0xF);
      (*(short *)(s + 0x45344)) = 0x6C;
      (*(short *)(s + 0x45346)) = 0x94;
      target_0200ea20(s + 0x45330, 1);
      target_0200aa2c(s + 0x45568, 0xE);
      {
        short *pos = (short *)(s + 283828);
        pos[0] = 64;
        pos[1] = 147;
      }
      target_0200ea20(s + 0x454A0, 1);
      target_0200aa2c(s + 0x456D8, 0xD);
      ((EndingPosition *)(s + 284196))->x = 207;
      ((EndingPosition *)(s + 284196))->y = 117;
      target_0200ea20(s + 0x45610, 1);
      (*(int *)(target_020c94f4 + 0x68)) = 0;
      (*(int *)(target_020c94f4 + 0x190)) = 0;
      target_021edba4(s, 0, target_021ee0b0, 2);
      target_021edde4(s, 0, target_021ee854, 0x11);
    }
    break;
  case 1:
    if (frame > 0x15E) {
      brightness = 0 - ((frame - 0x15E) * 2);
    } else if (frame <= 0x11) {
      brightness = ((frame - 9) * 2) - 0x10;
    } else {
      brightness = 0;
    }
    target_021edba4(s, frame - 0x10, target_021ee0b0, 2);
    elapsed = frame - 0x10;
    if (elapsed <= 0x78) {
      target_021edde4(s, elapsed, target_021ee854, 0x11);
    } else {

      target_021ed9a8(s, frame % 64, target_021ee264, 8);
    }
    if (frame > 0x112) {
      target_0200aa6c(s + 0x456D8, 0xC);
    } else if (frame > 0xD1) {
      target_0200aa6c(s + 0x45288, 0xA);
      target_0200aa6c(s + 0x453F8, 8);
    } else if (frame > 0x81) {
      target_0200aa2c(s + 0x45288, 9);
      target_0200aa2c(s + 0x453F8, 7);
      target_0200ea20(s + 0x454A0, 0);
      target_0200aa2c(s + 0x456D8, 0xB);
    }
    if (frame >= 0x166) {
      target_0200ea20(s + 0x451C0, 0);
      target_0200ea20(s + 0x45330, 0);
      target_0200ea20(s + 0x45610, 0);
      target_02007b0c((void *)((0xC * target_02007eb0(0x18)) + target_021a0a6c),
                      target_021f0d50, 0);
      target_0200b1c0(target_021a0b70, 0x10, target_02215d3c, 0, 1U);
      (*(short *)(s + 0x44EA8)) = 0xB1;
      (*(short *)(s + 0x44EAA)) = 0x89;
      target_0200aa2c(s + 0x44F5C, 0xA);
      target_0200ea20(s + 0x44E94, 1);
      (*(int *)(s + 0x45018)) = 2;
    }
    break;
  case 2:
    if (frame < 0x16F) {
      brightness = ((frame - 0x167) * 2) - 0x10;
    } else {
      brightness = 0;
    }
    target_021ed7c4(s, 0, target_021ee4c8, 0xC);
    target_021ed69c(s, 0, target_021ee708, 0xD);
    break;
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < -0x10) {
    brightness = -0x10;
  }
  (*(int *)(target_020c94f4 + 0x118)) = 2;
  (*(int *)(target_020c94f4 + 0x11C)) = 0x16;
  (*(int *)(target_020c94f4 + 0x12C)) = brightness;
  (*(int *)(target_020c94f4 + 0x240)) = 2;
  (*(int *)(target_020c94f4 + 0x244)) = 0x16;
  (*(int *)(target_020c94f4 + 0x254)) = brightness;
  if (frame >= 0x178) {
    return 1;
  }
  return 0;
}