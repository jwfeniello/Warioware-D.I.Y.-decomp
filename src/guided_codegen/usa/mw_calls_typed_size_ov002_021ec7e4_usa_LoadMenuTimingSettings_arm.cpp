typedef unsigned char u8;
extern "C" {
extern int target_021a2c04;
extern u8 target_021a5e24[], target_021b167e[], target_021a2d24[];
void target_020346e8(u8 *, int);
}

extern "C" void ov002_021ec7e4_usa_LoadMenuTimingSettings(u8 *scene) {
  scene[0x2ea1c] = 1;
  target_020346e8(scene + 0x2ea20, 0);
  u8 *settings = 0;
  switch (target_021a2c04) {
  case 0:
    settings = target_021b167e;
    break;
  case 1:
    settings = target_021a5e24;
    break;
  }
  if (settings) {
    *(int *)(scene + 0x2ea24) = settings[0];
    int speed = settings[1];
    *(int *)(scene + 0x2ea28) = speed == -1 ? 120 : 60 + speed * 10;
  } else {
    *(int *)(scene + 0x2ea24) = 0;
    *(int *)(scene + 0x2ea28) = 120;
  }
}
