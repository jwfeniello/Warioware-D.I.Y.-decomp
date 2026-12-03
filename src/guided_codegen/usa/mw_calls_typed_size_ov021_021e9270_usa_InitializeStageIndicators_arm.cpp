typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020c94f4[];
extern int target_020c0b70;
int target_020b3f68(int, int);
void target_0200ea20(void *, int), target_0200aa2c(void *, int),
    target_02005bb0(void *, int), target_02005b84(void *, int),
    target_021ebb28(void *, int);
}

extern "C" void ov021_021e9270_usa_InitializeStageIndicators(u8 *scene) {
  int offset;
  long stride;
  int score;
  long i;
  int j;
  int k;
  u8 *active;
  u8 *row;
  u8 *item;

  i = 0;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x68)) = 0;
  (*(int *)(target_020c94f4 + 0x6C)) = 1;
  (*(u16 *)(scene + 0x44C7C)) =
      (u16)(((*(u16 *)(scene + 0x44C7C)) & ~0xC00) | 0x400);
  (*(int *)(target_020c94f4 + 0x10)) =
      (int)((*(int *)(target_020c94f4 + 0x10)) | 2);
  (*(int *)(target_020c94f4 + 0x138)) =
      (int)((*(int *)(target_020c94f4 + 0x138)) | 2);
  do {
    target_0200ea20((void *)((((int)i) * 0x170) + (scene + 0x43138)), 0);
    i = (long)((int)i + 1);
  } while (((int)i) < 3);
  j = 0;
  do {
    stride = (long)(j * 0x170);
    i = (long)(scene + 0x43588 + ((int)stride));
    (*(int *)(((u8 *)i) + 0xFC)) =
        target_020b3f68(target_020c0b70 << 0xC, 0x78);
    target_0200ea20(((u8 *)i), 0);
    target_0200ea20(scene + 0x43B48 + ((int)stride), 0);
    j += 1;
  } while (j < 4);
  k = 0;
  while (k < (int)(*(int *)(scene + 0x411F4))) {
    stride = (long)(k * 0x170);
    active = scene + 0x43588 + ((int)stride);
    target_0200ea20(active, 1);
    row = scene + ((int)stride);
    (*(short *)(row + 0x4359C)) = (short)((k * 0x2E) + 0x3B);
    (*(short *)(row + 0x4359E)) = 0x79;
    target_0200aa2c(active + 0xC8, 0xB);
    k += 1;
  }
  target_0200aa2c(scene + 0x44BE0, 6);
  target_0200ea20(scene + 0x44B18, 1);
  (*(u16 *)(scene + 0x44C7C)) =
      (u16)(((*(u16 *)(scene + 0x44C7C)) & ~0xC00) | 0x400);
  (*(int *)(scene + 0x44C14)) = target_020b3f68(target_020c0b70 << 0xC, 0x78);
  target_02005bb0(scene + 0x411c8, 1);
  target_02005b84((scene + 0x411C8), 0x1BE);
  score = (*(int *)(scene + 0x411F8));
  if (score > 0x3E7) {
    score = 0x3E7;
  }
  target_021ebb28(scene, score);
}
