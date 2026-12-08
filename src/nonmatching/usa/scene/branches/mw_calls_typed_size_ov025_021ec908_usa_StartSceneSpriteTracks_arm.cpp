typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021f098c[];
extern int target_020c0b70;
int target_02007eb0(int), target_020b3f68(int, int);
void target_02007b0c(void *, void *, int), target_021ef5d0(void *),
    target_0200ea20(void *, int), target_0200aa6c(void *, int),
    target_0200d814(void *);
int target_0200d75c(void *, unsigned short, int, int, int, int);
}

extern "C" void ov025_021ec908_usa_StartSceneSpriteTracks(u8 *scene) {
  int i;

  (*(int *)(target_020c94f4 + 0x10)) =
      (int)((*(int *)(target_020c94f4 + 0x10)) | 2);
  (*(int *)(target_020c94f4 + 0x138)) =
      (int)((*(int *)(target_020c94f4 + 0x138)) | 2);
  target_02007b0c((void *)((0xC * target_02007eb0(0x14)) + target_021a0a6c),
                  target_021f098c, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x24)) + target_021a0a6c),
                  target_021f098c, 0);
  (*(int *)(target_020c94f4 + 0x30)) = 7;
  (*(int *)(target_020c94f4 + 0x158)) = 7;
  (*(int *)(target_020c94f4 + 0x68)) = 1;
  (*(int *)(target_020c94f4 + 0x6C)) = 1;
  (*(int *)(target_020c94f4 + 0x190)) = 1;
  (*(int *)(target_020c94f4 + 0x194)) = 1;
  target_021ef5d0(scene);
  target_0200ea20(scene + 0x42D5C, 1);
  target_0200ea20(scene + 0x43A4C, 1);
  target_0200ea20(scene + 0x43BBC, 1);
  target_0200ea20(scene + 0x42ECC, 1);
  target_0200ea20(scene + 0x4303C, 1);
  target_0200ea20(scene + 0x431AC, 0);
  target_0200ea20(scene + 0x4331C, 0);
  target_0200ea20(scene + 0x4348C, 0);
  target_0200ea20(scene + 0x435FC, 0);
  i = 0;
  do {
    target_0200ea20((void *)((i * 0x170) + (scene + 0x4290C)), 1);
    i += 1;
  } while (i < 3);
  (*(short *)(scene + 0x42EE0)) = 0;
  (*(short *)(scene + 0x42EE2)) = 0;
  target_0200d814(scene + 0x42EF0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0, target_020c0b70), 3,
                  0x76, 0x56, 2);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x1E0, target_020c0b70), 3,
                  0x76, 0x7B, 2);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x258, target_020c0b70), 4,
                  0x78, 0x7D, 0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x1BA8, target_020c0b70),
                  4, 0x78, 0x7D, 0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x1C20, target_020c0b70),
                  8, 0x78, 0x7D, 0);
  (*(u8 *)(scene + 0x42EF8)) = (u8)((*(u8 *)(scene + 0x42EF8)) & ~2);
  target_0200ea20(scene + 0x4376C, 1);
  (*(short *)(scene + 0x43780)) = 0;
  (*(short *)(scene + 0x43782)) = 0;
  target_0200d814(scene + 0x43790);
  target_0200d75c((scene + 0x43790), target_020b3f68(0, target_020c0b70), 0x10,
                  0x10E, 0x82, 1);
  target_0200d75c((scene + 0x43790), target_020b3f68(0x1BA8, target_020c0b70),
                  0x10, 0x93, 0x82, 1);
  target_0200d75c((scene + 0x43790), target_020b3f68(0x1C20, target_020c0b70),
                  -1, -0x20, -0x20, 1);
  (*(u8 *)(scene + 0x43798)) = (u8)((*(u8 *)(scene + 0x43798)) & ~2);
  target_0200ea20(scene + 0x438DC, 0);
  (*(short *)(scene + 0x438F0)) = 0;
  (*(short *)(scene + 0x438F2)) = 0;
  target_0200d814(scene + 0x43900);
  target_0200d75c((scene + 0x43900), target_020b3f68(0, target_020c0b70), -1,
                  0x150, 0x2E, 1);
  target_0200d75c((scene + 0x43900), target_020b3f68(0x258, target_020c0b70),
                  0x13, 0x150, 0x2E, 1);
  target_0200d75c((scene + 0x43900), target_020b3f68(0x690, target_020c0b70),
                  0x13, 0x80, 0x2E, 1);
  target_0200d75c((scene + 0x43900), target_020b3f68(0x2C88, target_020c0b70),
                  0x13, 0x80, 0x2E, 1);
  target_0200d75c((scene + 0x43900), target_020b3f68(0x30C0, target_020c0b70),
                  0x13, -0x50, 0x2E, 1);
  (*(u8 *)(scene + 0x43908)) = (u8)((*(u8 *)(scene + 0x43908)) & ~2);
  target_0200aa6c(scene + 0x43104, 0xE);
  (*(signed char *)(scene + 0x44FFA)) = 0;
}