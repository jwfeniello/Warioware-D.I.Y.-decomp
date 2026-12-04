typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0ad0[],
    target_021a0af8[], target_021a0b48[], target_021a0b5c[], target_021ee15c[],
    target_021ee248[], target_021ee258[], target_021ee26c[], target_021ee280[],
    target_021ee294[], target_021ee2a4[], target_021ee2b8[], target_021ee2cc[];
extern short target_020ba9c0[];
int target_02007eb0(int), target_0208f6e8(int);
void target_0200136c(void *), target_02007a58(void *, void *, int),
    target_020088e0(int, void *, int, int),
    target_0200aff0(int, void *, int, int), target_02008ddc(void *, int, int),
    target_02009380(void *, void *, int, int),
    target_020118bc(void *, int, int, int), target_0200ea20(void *, int),
    target_0200aa2c(void *, int), target_02010eb0(void *, void *),
    target_02005b84(void *, int), target_02005ba4(void *, int);
}

extern "C" void ov021_021ebbb4_usa_InitializeAffineSceneIntro(u8 *scene) {
  int offset;
  int i;
  int j;
  u8 *actors;

  target_0200136c(target_021ee15c);
  (*(int *)(target_020c94f4 + 0x130)) = 1;
  (*(int *)(target_020c94f4 + 0x10)) = 0x1D;
  (*(int *)(target_020c94f4 + 0x138)) = 0x1D;
  (*(int *)(target_020c94f4 + 0x48)) = 4;
  (*(int *)(target_020c94f4 + 0x170)) = 4;
  (*(int *)(target_020c94f4 + 0xC)) = 0;
  (*(int *)(target_020c94f4 + 0x134)) = 0;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x6C)) = 2;
  (*(int *)(target_020c94f4 + 0x70)) = 3;
  (*(int *)(target_020c94f4 + 0x18C)) = 0;
  (*(int *)(target_020c94f4 + 0x194)) = 2;
  (*(int *)(target_020c94f4 + 0x198)) = 1;
  (*(int *)(target_020c94f4 + 0x34)) = 2;
  (*(int *)(target_020c94f4 + 0x4C)) = 0;
  (*(int *)(target_020c94f4 + 0x15C)) = 2;
  (*(int *)(target_020c94f4 + 0x178)) = 1;
  target_02007a58((0xC * target_02007eb0(0x14)) + target_021a0a6c,
                  target_021ee248, 0);
  target_02007a58((0xC * target_02007eb0(0x24)) + target_021a0a6c,
                  target_021ee248, 0);
  target_02007a58((0xC * target_02007eb0(0x18)) + target_021a0a6c,
                  target_021ee248, 0);
  target_02007a58((0xC * target_02007eb0(0x28)) + target_021a0a6c,
                  target_021ee248, 0);
  target_020088e0(0x16, target_021ee258, 0, 0);
  target_020088e0(0x26, target_021ee26c, 0, 0);
  target_020088e0(0x27, target_021ee280, 0, 0);
  target_0200aff0(0x30, target_021ee294, 0, 0);
  target_02008ddc(target_021a0af8, 2, 0);
  target_02008ddc(target_021a0b48, 2, 0);
  target_02008ddc(target_021a0b5c, 1, 1);
  target_02009380(target_021a0af8, target_021ee2a4, 0, 0);
  target_02009380(target_021a0b48, target_021ee2b8, 0, 0);
  target_02009380(target_021a0b5c, target_021ee2cc, 0, 0);
  j = 0;
  (*(signed char *)(target_021a0ad0 + 0x38)) = 1;
  (*(signed char *)(target_021a0ad0 + 0x88)) = 1;
  (*(signed char *)(target_021a0ad0 + 0x9C)) = 1;
  actors = scene + 0x42898;
  do {
    offset = j * 0x170;
    target_020118bc(actors + offset, (*(int *)(scene + 0x422F4)),
                    (*(int *)(scene + 0x422F8)), 0);
    (*(short *)(scene + offset + 0x42a04)) = 0x18;
    target_0200ea20(actors + offset, 0);
    j += 1;
  } while (j < 6);
  target_0200aa2c(scene + 0x42960, 1);
  (*(short *)(scene + 0x428AC)) = 0x82;
  (*(short *)(scene + 0x428AE)) = 0x87;
  target_0200aa2c(scene + 0x42AD0, 3);
  (*(short *)(scene + 0x42A1C)) = 0xB1;
  (*(short *)(scene + 0x42A1E)) = 0x8B;
  (*(short *)(scene + 0x42B74)) = 0x28;
  (*(u16 *)(scene + 0x42B6C)) =
      (u16)(((*(u16 *)(scene + 0x42B6C)) & ~0xC00) | 0x800);
  target_0200aa2c(scene + 0x42C40, 4);
  (*(short *)(scene + 0x42B8C)) = 0xB1;
  (*(short *)(scene + 0x42B8E)) = 0x40;
  (*(u16 *)(scene + 0x42CDC)) =
      (u16)(((*(u16 *)(scene + 0x42CDC)) & ~0xC00) | 0xC00);
  target_0200aa2c(scene + 0x42DB0, 5);
  (*(short *)(scene + 0x42CFC)) = 0x50;
  (*(short *)(scene + 0x42CFE)) = 0x40;
  (*(u16 *)(scene + 0x42E4C)) =
      (u16)(((*(u16 *)(scene + 0x42E4C)) & ~0xC00) | 0xC00);
  target_0200aa2c(scene + 0x42F20, 2);
  (*(short *)(scene + 0x42E6C)) = 0x48;
  (*(short *)(scene + 0x42E6E)) = 0x48;
  (*(short *)(scene + 0x42FC4)) = 0x28;
  target_0200aa2c(scene + 0x43090, 8);
  (*(short *)(scene + 0x42FDC)) = 0x80;
  (*(short *)(scene + 0x42FDE)) = 0xD9;
  i = 0;
  (*(u16 *)(scene + 0x4312C)) =
      (u16)(((*(u16 *)(scene + 0x4312C)) & ~0xC00) | 0x800);
  do {
    target_02010eb0(scene + 0x2704, scene + 0x42898 + i * 368);
    i += 1;
  } while (i < 6);
  int angle = (int)(880.f * (65536.f / 360.f));
  int idx = ((angle % 65536) >> 4) * 2;
  int scale = target_0208f6e8(0x2ccc);
  int sine = (target_020ba9c0[idx] * scale) >> 12;
  (*(int *)(target_020c94f4 + 0x1BC)) =
      ((target_020ba9c0[idx + 1] * scale) >> 12);
  (*(int *)(target_020c94f4 + 0x1C0)) = sine;
  (*(int *)(target_020c94f4 + 0x1C4)) = (int)(0 - sine);
  (*(int *)(target_020c94f4 + 0x1C8)) =
      ((target_020ba9c0[idx + 1] * scale) >> 12);
  (*(int *)(scene + 0x461A0)) = 0;
  (*(int *)(scene + 0x461A8)) = 0;
  target_02005b84((scene + 0x411C8), 0x1BC);
  target_02005ba4(scene + 0x42890, 273);
}