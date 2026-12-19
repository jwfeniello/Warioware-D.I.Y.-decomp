/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateCommand ov025_021eafc0_usa_SetSceneTransitionFrames
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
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
extern int target_021efe28[], target_021efe78[];
extern u8 target_021a0af8[], target_021a0b48[];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void NineVoltStage_UpdateCommand(u8 *scene,
                                                            int time) {
  if (time < 0 || time > 10 << 12)
    return;
  int frame = time >> 12;
  if (frame >= 10)
    frame = 9;
  LoadSceneBackgroundCharData(22, target_021efe28[frame], 0, 1);
  if (scene[0x44fe0])
    LoadTileResourceAt(target_021a0af8, 0, scene + 0x4259c + frame * 20);
  else
    LoadTileResourceAt(target_021a0af8, 0, scene + 0x4240c + frame * 20);
  LoadSceneBackgroundCharData(38, target_021efe78[frame], 0, 1);
  if (scene[0x44fe0])
    LoadTileResourceAt(target_021a0b48, 0, scene + 0x42664 + frame * 20);
  else
    LoadTileResourceAt(target_021a0b48, 0, scene + 0x424d4 + frame * 20);
  gScreens.primary &= ~2;
  gScreens.secondary &= ~2;
}
