
typedef unsigned char u8;
extern "C" {
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x54];
  int priority;
  u8 p3[0xcc];
  unsigned secondary;
};
extern Display target_020c94f4;
void target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
void target_021ec804(u8 *);
extern int target_021ed4f4[][7], target_021ed59c[][9];
extern u8 target_021a0af8[], target_021a0b48[];
}
extern "C" void ov026_021e9afc_usa_UpdateSceneDisplayLayers(u8 *scene,
                                                            int time) {
  target_021ec804(scene);
  int frame = 10 - (time >> 12);
  if (frame < 0)
    frame = 0;
  if (frame > 6)
    target_020c94f4.primary &= ~4;
  else {
    target_020c94f4.primary |= 4;
    target_02008a28(22, target_021ed4f4[*(int *)(scene + 0x43e54)][frame], 0,
                    1);
    target_02008fac(target_021a0af8, 0, scene + 271156 + frame * 20);
  }
  if (frame > 8)
    target_020c94f4.secondary &= ~4;
  else {
    target_020c94f4.secondary |= 4;
    target_02008a28(38, target_021ed59c[*(int *)(scene + 0x43e54)][frame], 0,
                    1);
    target_02008fac(target_021a0b48, 0, scene + 271296 + frame * 20);
  }
}
