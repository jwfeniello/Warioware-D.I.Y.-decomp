
typedef unsigned char u8;
extern "C" {
extern int target_021ed34c[];
void target_0200ea20(u8 *, int), target_021ece94(u8 *),
    target_021ed0b4(u8 *, u8 *, int), target_021ed220(u8 *, int),
    target_021ed160(u8 *, int);
}
extern "C" int ov021_021eba04_usa_UpdateScenePhase(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame + 660 >= target_021ed34c[(*(int *)(scene + 0x461a4))] &&
      (*(int *)(scene + 0x461a4)) < 6) {
    ++(*(int *)(scene + 0x461a4));
    switch ((*(int *)(scene + 0x461a4))) {
    case 5:
      target_0200ea20(scene + 0x44c88, 0);
      target_0200ea20(scene + 0x44df8, 0);
      target_021ece94(scene);
      break;
    case 6:
      break;
    }
  }
  int elapsed =
      (*(int *)(scene + 0x461a4)) == 0
          ? frame + 660
          : frame + 660 - target_021ed34c[(*(int *)(scene + 0x461a4)) - 1];
  switch ((*(int *)(scene + 0x461a4))) {
  case 4:
    target_021ed0b4(scene, scene + 0x44c88, elapsed);
    break;
  case 5:
    target_021ed220(scene, 16 - elapsed / 2);
    break;
  case 6:
    target_021ed160(scene, elapsed);
    break;
  }
  return frame + 660 > 900;
}
