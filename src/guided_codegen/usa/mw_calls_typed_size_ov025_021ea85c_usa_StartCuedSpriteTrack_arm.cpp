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

extern "C" void ov025_021ea85c_usa_StartCuedSpriteTrack(u8 *scene) {
  int i;
  int j;

  i = 0;
  do {
    target_0200ea20((void *)((i * 0x170) + (scene + 0x4290C)), 1);
    i += 1;
  } while (i < 3);
  (*(int *)(scene + 0x42E58)) = target_020b3f68(target_020c0b70 << 0xC, 0x78);
  target_0200ea20(scene + 0x42D5C, 0);
  target_0200ea20(scene + 0x42D5C, 1);
  (*(short *)(scene + 0x42D70)) = 0x78;
  (*(short *)(scene + 0x42D72)) = 0x14;
  target_0200ea20(scene + 0x43A4C, 1);
  target_0200ea20(scene + 0x43BBC, 1);
  target_0200ea20(scene + 0x42ECC, 1);
  if ((*(u8 *)(scene + 0x44FED)) == 0) {
    target_0200ea20(scene + 0x4303C, 1);
  }
  target_0200ea20(scene + 0x431AC, 0);
  target_0200ea20(scene + 0x4331C, 0);
  target_0200ea20(scene + 0x4348C, 0);
  target_0200ea20(scene + 0x435FC, 0);
  target_0200ea20(scene + 0x4376C, 0);
  target_0200ea20(scene + 0x438DC, 0);
  (*(short *)(scene + 0x42EE0)) = 0;
  (*(short *)(scene + 0x42EE2)) = 0;
  target_0200aa2c(scene + 0x42F94, 5);
  target_0200d814(scene + 0x42EF0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0, target_020c0b70), 5,
                  0x78, 0x7D, 0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0xB40, target_020c0b70), 5,
                  0x78, 0x7D, 0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0xBB8, target_020c0b70), 4,
                  0x78, 0x7D, 0);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x30C0, target_020c0b70),
                  4, 0x78, 0x7D, 0);
  target_0200d7bc(scene + 0x42EF0,
                  (u16)target_020b3f68(0x3138, target_020c0b70), 3, 0x76, 0x7B,
                  4U, 1U, 0x117);
  target_0200d75c((scene + 0x42EF0), target_020b3f68(0x3570, target_020c0b70),
                  3, 0x76, 0x56, 4);
  (*(u8 *)(scene + 0x42EF8)) = (u8)((*(u8 *)(scene + 0x42EF8)) & ~2);
  (*(int *)(target_020c94f4 + 0x10)) =
      (int)((*(int *)(target_020c94f4 + 0x10)) | 2);
  (*(int *)(target_020c94f4 + 0x138)) =
      (int)((*(int *)(target_020c94f4 + 0x138)) | 2);
  if ((*(u8 *)(scene + 0x44FE1)) != 0) {
    target_021ef734(scene);
    target_0200ea20(scene + 0x43D2C, 1);
    target_0200ea20(scene + 0x4303C, 0);
    j = 0;
    do {
      target_0200ea20((void *)((j * 0x170) + (scene + 0x4290C)), 0);
      j += 1;
    } while (j < 3);
  } else {
    target_021ef5d0(scene);
    target_0200ea20(scene + 0x43D2C, 0);
  }
  (*(signed char *)(scene + 0x44FF8)) = 0;
  (*(signed char *)(scene + 0x44FF9)) = 0;
  (*(int *)(scene + 0x44FDC)) = 0;
  (*(int *)(target_020c94f4 + 0xBC)) = 0;
  (*(int *)(target_020c94f4 + 0x1E4)) = 0;
  (*(int *)(target_020c94f4 + 0x68)) = 1;
  (*(int *)(target_020c94f4 + 0x6C)) = 1;
  (*(int *)(target_020c94f4 + 0x190)) = 1;
  (*(int *)(target_020c94f4 + 0x194)) = 1;
  target_02005bb0(scene + 0x411c8, 1);
  target_02005b84((scene + 0x411C8), 0x1EF);
}
