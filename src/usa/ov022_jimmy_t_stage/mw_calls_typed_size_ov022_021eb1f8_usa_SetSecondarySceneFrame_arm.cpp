/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSecondarySceneFrame ov022_021eb1f8_usa_SetSecondarySceneFrame
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define SetSpritePosition_021e8ae4 target_021e8ae4
/* NAMES END */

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
extern Display gScreens;
extern int target_021ed1c4[];
extern Point target_021ebb44[][4];
extern u8 target_021a0af8[], target_021a0b48[];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *),
    SetSpriteAnimationIndex(u8 *, int), SetSpritePosition_021e8ae4(u8 *, short, short);
}
extern "C" void SetSecondarySceneFrame(u8 *scene, int frame,
                                                          int animate,
                                                          int all) {
  if (frame < 0) {
    gScreens.second &= ~4;
    return;
  }
  gScreens.second |= 4;
  LoadSceneBackgroundCharData(38, target_021ed1c4[frame], 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x425c8 + frame * 20);
  int count = *(int *)(scene + 0x411f4);
  if (all)
    count = 4;
  for (int i = 0; i < count; i++) {
    if (animate) {
      if (frame == 53)
        SetSpriteAnimationIndex(((SceneSprite *)(scene + 0x43184))[i].animation, 15);
      else
        SetSpriteAnimationIndex(((SceneSprite *)(scene + 0x43184))[i].animation, 12);
    }
    SetSpritePosition_021e8ae4((u8 *)(((SceneSprite *)(scene + 0x43184)) + i),
                    (short)target_021ebb44[frame][i].x,
                    (short)target_021ebb44[frame][i].y);
  }
}
