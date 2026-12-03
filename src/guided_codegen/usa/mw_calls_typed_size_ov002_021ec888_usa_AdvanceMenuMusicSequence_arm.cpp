typedef unsigned char u8;
extern "C" {
extern u8 target_021a5d24[], target_0219f010[], target_021a2d24[],
    target_021a5e24[], target_021b167e[];
extern int target_021a2c04;
int target_0202da58(u8 *);
void target_020346e8(u8 *, int), target_02034728(u8 *, int),
    target_021eca48(u8 *, u8 *, u8 *, int, int, int),
    target_021ecb58(u8 *, u8 *, u8 *, int, int);
}

extern "C" void ov002_021ec888_usa_AdvanceMenuMusicSequence(u8 *scene) {
  if (target_0219f010[208]) {
    u8 *data = target_021a2d24 + 0x3000;
    if (data && target_0202da58(data)) {
      target_02034728(scene + 0x2ea20,
                      *(int *)(scene + (*(int **)(scene))[-3] + 28));
      if (!scene[0x2ea38])
        return;
      u8 *song = 0;
      switch (target_021a2c04) {
      case 0:
        song = target_021b167e;
        break;
      case 1:
        song = target_021a5e24;
        break;
      }
      if (*(int *)(scene + 0x2ea2c) >= song[2] * 32) {
        target_020346e8(scene + 0x2ea20, 0);
        target_02034728(scene + 0x2ea20,
                        *(int *)(scene + (*(int **)(scene))[-3] + 28));
      }
      int tick = *(int *)(scene + 0x2ea2c);
      int measure = tick / 32, beat = tick % 32;
      int played = 0;
      if (measure < song[6]) {
        u8 *pattern = song + 7 + measure * 276;
        for (int i = 0; i < 4; i++) {
          int note = *(signed char *)(pattern + beat + i * 32);
          if (note != -1) {
            target_021eca48(scene, song, pattern, i + 11, i, note);
            played = 1;
          }
        }
        for (int i = 0; i < 4; i++) {
          int drum = *(signed char *)(pattern + beat + i * 32 + 128);
          if (drum != -1) {
            target_021ecb58(scene, song, pattern, 15, drum);
            played = 1;
          }
        }
        if (played)
          target_02034728(scene + 0x2ea20, 0);
      }
    }
  }
}
