
struct SceneSprite {
  unsigned char prefix[0xc8];
  unsigned char animation[0xa8];
};
typedef unsigned char u8;
struct Display {
  u8 pad[16];
  unsigned first;
  u8 pad2[0x124];
  unsigned second;
};
struct Point {
  int x, y;
};
extern "C" {
extern Display target_020c94f4;
extern int target_021ed1c4[];
extern Point target_021ebb44[][4];
extern u8 target_021a0af8[], target_021a0b48[];
void target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *),
    target_0200aa2c(u8 *, int), target_021e8ae4(u8 *, short, short);
}
extern "C" void ov022_021eb1f8_usa_SetSecondarySceneFrame(u8 *scene, int frame,
                                                          int animate,
                                                          int all) {
  if (frame < 0) {
    target_020c94f4.second &= ~4;
    return;
  }
  target_020c94f4.second |= 4;
  target_02008a28(38, target_021ed1c4[frame], 0, 1);
  target_02008fac(target_021a0b48, 0, scene + 0x425c8 + frame * 20);
  int count = *(int *)(scene + 0x411f4);
  if (all)
    count = 4;
  for (int i = 0; i < count; i++) {
    if (animate) {
      if (frame == 53)
        target_0200aa2c(((SceneSprite *)(scene + 0x43184))[i].animation, 15);
      else
        target_0200aa2c(((SceneSprite *)(scene + 0x43184))[i].animation, 12);
    }
    target_021e8ae4((u8 *)(((SceneSprite *)(scene + 0x43184)) + i),
                    (short)target_021ebb44[frame][i].x,
                    (short)target_021ebb44[frame][i].y);
  }
}
