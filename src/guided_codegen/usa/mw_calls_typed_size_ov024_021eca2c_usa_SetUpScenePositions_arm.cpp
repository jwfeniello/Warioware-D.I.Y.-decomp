
typedef unsigned char u8;
struct Display {
  u8 pad[0x68];
  int a, b;
  u8 pad2[0x120];
  int c, d;
};
extern "C" {
extern Display target_020c94f4;
extern int target_020c0b70;
extern short target_021ef908[], target_021ef900[];
int target_021ef6ec(u8 *, int, int);
void target_0200aa2c(u8 *, int), target_0200ea20(u8 *, int),
    target_021ef748(u8 *, int), target_0200aa6c(u8 *, int),
    target_021ef674(u8 *, int);
}
extern "C" void ov024_021eca2c_usa_SetUpScenePositions(u8 *scene) {
  target_0200aa2c(scene + 0x43280,
                  target_021ef6ec(scene, *(int *)(scene + 0x411f4) + 1, 0));
  *(int *)(scene + 0x432b4) = (target_020c0b70 << 12) / 120;
  target_0200ea20(scene + 0x431b8, 1);
  *(int *)(scene + 0x4474c) = *(int *)(scene + 0x44748);
  *(int *)(scene + 0x44750) = *(int *)(scene + 0x4474c) + (170 << 12);
  *(int *)(scene + 0x44754) = 114 << 12;
  target_021ef748(scene, *(int *)(scene + 0x44754) >> 12);
  if (*(int *)(scene + 0x411f4)) {
    target_0200aa2c(scene + 0x433f0,
                    target_021ef908[*(int *)(scene + 0x411f4)]);
    target_0200aa2c(scene + 0x43560,
                    target_021ef900[*(int *)(scene + 0x411f4)]);
  }
  target_0200ea20(scene + 0x43328, 0);
  target_0200ea20(scene + 0x43498, 0);
  target_0200aa6c(scene + 0x43f70, 0);
  target_021ef674(scene, 1);
  target_020c94f4.a = 1;
  target_020c94f4.b = 1;
  target_020c94f4.c = 1;
  target_020c94f4.d = 1;
  scene[0x46307] = 0;
}
