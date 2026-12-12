/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPrimarySceneVariant ov024_021ef200_usa_SetPrimarySceneVariant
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
extern int target_021efa44[], target_021f111c[];
extern u8 target_021a0af8[];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void SetPrimarySceneVariant(u8 *scene,
                                                          int frame) {
  if (!frame)
    frame += *(int *)(scene + 0x4475c);
  if (frame >= 21 && frame <= 25)
    frame += 5 * *(int *)(scene + 0x4475c);
  if (*(int *)(scene + 0x44760) != -1 && *(int *)(scene + 0x44760) == frame)
    return;
  if (frame < 0) {
    gScreens.primary &= ~4;
    *(int *)(scene + 0x44760) = -1;
    return;
  }
  gScreens.primary |= 4;
  LoadSceneBackgroundCharData(22, target_021f111c[target_021efa44[frame]], 0, 1);
  LoadTileResourceAt(target_021a0af8, 0, scene + 271188 + frame * 20);
  *(int *)(scene + 0x44760) = frame;
}
