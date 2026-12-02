
typedef unsigned char u8;
extern "C" {
int target_0200c558(int, int, int, int, int);
void target_02005ba4(u8 *, int);
void target_021e42ec(u8 *, u8 *), target_021ef944(u8 *, int),
    target_021efc74(u8 *);
int target_0200eeec(u8 *);
}
extern "C" void ov025_021eac88_usa_UpdateTimedSceneScroll(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame >= 11 && frame <= 45) {
    (*(int *)(scene + 0x44fdc)) = target_0200c558(frame, 11, 45, 0, 384 << 12);
    if (!scene[0x44ff8]) {
      target_02005ba4(scene + 0x44ff0, 0x118);
      target_021e42ec(scene, scene + 0x44ff0);
      scene[0x44ff8] = 1;
    }
  }
  if ((*(int *)(scene + 0x44fdc)) > (384 << 12))
    (*(int *)(scene + 0x44fdc)) = 384 << 12;
  target_021ef944(scene, (*(int *)(scene + 0x44fdc)));
  target_021efc74(scene);
  if (!scene[0x44ff9] && target_0200eeec(scene + 0x42ecc) <= 104) {
    target_02005ba4(scene + 0x44ff0, 0x119);
    target_021e42ec(scene, scene + 0x44ff0);
    scene[0x44ff9] = 1;
  }
}
