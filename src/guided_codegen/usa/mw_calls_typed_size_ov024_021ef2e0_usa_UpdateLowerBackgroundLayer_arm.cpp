/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateLowerBackgroundLayer ov024_021ef2e0_usa_UpdateLowerBackgroundLayer
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */

typedef unsigned char u8;
struct Display {
  u8 p[16];
  unsigned primary;
  u8 p2[0x124];
  unsigned secondary;
};
extern "C" {
extern Display gScreens;
const int extern target_021ef9a8[];
int extern target_021f111c[];
extern u8 target_021a0b48[];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
}

extern "C" void UpdateLowerBackgroundLayer(u8 *scene,
                                                              int frame) {
  if (!frame)
    frame += *(int *)(scene + 0x4475c);
  if (frame >= 12 && frame <= 16)
    frame += 5 * *(int *)(scene + 0x4475c);
  if (*(int *)(scene + 0x44764) != -1 && *(int *)(scene + 0x44764) == frame)
    return;
  if (frame < 0) {
    gScreens.secondary &= ~4;
    *(int *)(scene + 0x44764) = -1;
    return;
  }
  gScreens.secondary |= 4;
  LoadSceneBackgroundCharData(38, target_021f111c[target_021ef9a8[frame]], 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x42750 + frame * 20);
  *(int *)(scene + 0x44764) = frame;
}
