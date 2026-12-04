typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0af8[],
    target_021a0b48[], target_021a0b70[], target_021ed7d4[], target_021ed7e0[],
    target_021ed8d4[], target_022180ac[], target_0221a974[];
int target_02007eb0(int);
void target_0200136c(void *), target_0200b1c0(void *, int, void *, int, int),
    target_02007a58(void *, void *, int), target_02007b0c(void *, void *, int),
    target_01ff87cc(void *, int, int), target_02008fac(void *, int, void *),
    target_020118bc(void *, int, int, int), target_0200aa2c(void *, int),
    target_0200ea20(void *, int), target_02010eb0(void *, void *),
    target_02005b84(void *, int);
}

extern "C" void
ov022_021e87b8_usa_InitializeBackgroundAndSpriteGroup(u8 *scene) {
  int offset;
  int i;
  int j;
  u8 *actor;

  target_0200136c(target_021ed7d4);
  (*(int *)(target_020c94f4 + 0x10)) = 0x15;
  (*(int *)(target_020c94f4 + 0x138)) = 0x15;
  (*(int *)(target_020c94f4 + 0x30)) = 2;
  (*(int *)(target_020c94f4 + 0x158)) = 2;
  (*(int *)(target_020c94f4 + 0x48)) = 4;
  (*(int *)(target_020c94f4 + 0x170)) = 4;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x68)) = 1;
  (*(int *)(target_020c94f4 + 0x6C)) = 2;
  (*(int *)(target_020c94f4 + 0x18C)) = 0;
  (*(int *)(target_020c94f4 + 0x190)) = 1;
  (*(int *)(target_020c94f4 + 0x194)) = 2;
  target_0200b1c0(target_021a0b70, 0x10, target_022180ac, 0, 1U);
  target_0200b1c0(target_021a0b70, 0x20, target_0221a974, 0, 1U);
  target_02007a58((0xC * target_02007eb0(0x14)) + target_021a0a6c,
                  target_021ed7e0, 0);
  target_02007a58((0xC * target_02007eb0(0x24)) + target_021a0a6c,
                  target_021ed7e0, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x18)) + target_021a0a6c),
                  target_021ed8d4, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x28)) + target_021a0a6c),
                  target_021ed8d4, 0);
  target_01ff87cc(scene + 0x4230C, 0x16, 0);
  target_02008fac(target_021a0af8, 0, scene + 0x424EC);
  target_01ff87cc(scene + 0x423AC, 0x26, 0);
  target_02008fac(target_021a0b48, 0, scene + 0x4253C);
  target_020118bc(scene + 0x43FF0, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x4415C)) = 0x28;
  (*(short *)(scene + 0x44004)) = 0x80;
  (*(short *)(scene + 0x44006)) = 0x80;
  target_0200aa2c(scene + 0x440B8, 0x10);
  target_0200ea20(scene + 0x43FF0, 0);
  target_020118bc(scene + 0x44160, (*(int *)(scene + 0x422F4)),
                  (*(int *)(scene + 0x422F8)), 0);
  (*(short *)(scene + 0x442CC)) = 0x18;
  (*(short *)(scene + 0x44174)) = 0x46;
  (*(short *)(scene + 0x44176)) = 0x82;
  target_0200aa2c(scene + 0x44228, 6);
  target_0200ea20(scene + 0x44160, 0);
  i = 0;
  do {
    offset = i * 0x170;
    actor = scene + 0x43184 + offset;
    target_020118bc(actor, (*(int *)(scene + 0x42304)),
                    (*(int *)(scene + 0x42308)), 0);
    (*(short *)(scene + offset + 0x432f0)) = 0x28;
    target_0200aa2c(actor + 0xC8, 0);
    target_0200ea20(actor, 0);
    i += 1;
  } while (i < 4);
  target_02010eb0(scene + 0x2704, scene + 0x43ff0);
  target_02010eb0(scene + 0x2704, scene + 0x44160);
  j = 0;
  do {
    target_02010eb0(scene + 0x2704, scene + 0x43184 + j * 368);
    j += 1;
  } while (j < 4);
  (*(int *)(scene + 0x442D0)) = 0;
  target_02005b84((scene + 0x411C8), 0x17E);
}