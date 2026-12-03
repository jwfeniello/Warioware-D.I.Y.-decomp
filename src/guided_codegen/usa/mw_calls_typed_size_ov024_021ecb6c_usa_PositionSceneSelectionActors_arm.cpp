typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[];
extern short target_021ef900[], target_021ef908[];
extern int target_020c0b70;
int target_020b3f68(int, int), target_021ef6ec(void *, int, int);
void target_0200aa2c(void *, int), target_0200ea20(void *, int),
    target_021ef674(void *, int), target_021ef748(void *, int);
}

extern "C" void ov024_021ecb6c_usa_PositionSceneSelectionActors(u8 *scene) {
  int position;
  int selection;
  int i;

  target_0200aa2c(scene + 0x43280,
                  target_021ef6ec(scene, (*(int *)(scene + 0x411F4)), 0));
  (*(int *)(scene + 0x432B4)) = target_020b3f68(target_020c0b70 << 0xC, 0x78);
  target_0200ea20(scene + 0x431B8, 1);
  position = (*(int *)(scene + 0x44748));
  (*(int *)(scene + 0x4474C)) = position;
  (*(int *)(scene + 0x44750)) = (int)(position + 0x2AA000);
  target_021ef674(scene, 1);
  i = 0;
  do {
    target_0200ea20((void *)((i * 0x170) + (scene + 0x438E8)), 1);
    i += 1;
  } while (i < 4);
  target_0200aa2c(scene + 0x44530, 0xD);
  (*(short *)(scene + 0x4447C)) = 0x180;
  (*(short *)(scene + 0x4447E)) = 0x60;
  target_0200ea20(scene + 0x44468, 0);
  target_0200aa2c(scene + 0x440E0, 0);
  (*(short *)(scene + 0x4402C)) = 0x80;
  (*(short *)(scene + 0x4402E)) = 0x6E;
  target_0200ea20(scene + 0x44018, 0);
  selection = (*(int *)(scene + 0x411F4)) - 1;
  if (selection < 0) {
    selection = 0;
  }
  if (selection > 3) {
    selection = 3;
  }
  target_0200aa2c(scene + 0x433F0, target_021ef908[selection]);
  target_0200aa2c(scene + 0x43560, target_021ef900[selection]);
  target_0200ea20(scene + 0x43328, 0);
  target_0200ea20(scene + 0x43498, 0);
  (*(int *)(scene + 0x44754)) = 0x1C8000;
  target_021ef748(scene, (*(int *)(scene + 0x44754)) >> 12);
  {
    short y = (short)(((int)(*(int *)(scene + 0x44754)) >> 0xC) - 0xC0);
    *(short *)(scene + 0x4419C) = 0x80;
    *(short *)(scene + 0x4419E) = y;
  }
  target_0200aa2c(scene + 0x44250, 0xB);
  target_0200ea20(scene + 0x44188, 1);
  (*(int *)(target_020c94f4 + 0x68)) = 1;
  (*(int *)(target_020c94f4 + 0x6C)) = 1;
  (*(int *)(target_020c94f4 + 0x190)) = 1;
  (*(int *)(target_020c94f4 + 0x194)) = 1;
}
