/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStageBackgroundFrames ov026_021e97a4_usa_UpdateStageBackgroundFrames
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define SetSceneSpriteFromTransferValue target_021ec804
/* NAMES END */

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
extern Display gScreens;
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
void SetSceneSpriteFromTransferValue(u8 *);
extern int target_021ed4f4[][7], target_021ed59c[][9];
extern u8 target_021a0af8[], target_021a0b48[];
}
extern "C" void SetControlVisibility(u8 *, int);

extern "C" void UpdateStageBackgroundFrames(u8 *s,
                                                               int time) {
  SetSceneSpriteFromTransferValue(s);
  if (time < 0)
    return;
  int frame = (time >> 12) - 1;
  if (frame < 0)
    frame = 0;
  if (frame <= 6) {
    LoadSceneBackgroundCharData(22, target_021ed4f4[*(int *)(s + 0x43e54)][frame], 0, 1);
    LoadTileResourceAt(target_021a0af8, 0, s + 271156 + frame * 20);
  } else {
    gScreens.primary &= ~4;
  }
  if (frame <= 8) {
    LoadSceneBackgroundCharData(38, target_021ed59c[*(int *)(s + 0x43e54)][frame], 0, 1);
    LoadTileResourceAt(target_021a0b48, 0, s + 271296 + frame * 20);
  } else {
    gScreens.secondary &= ~4;
  }
  gScreens.primary &= ~2;
  for (int i = 0; i < 3; ++i)
    SetControlVisibility(s + 271844 + i * 368, 0);
  for (int i = 0; i < 4; ++i)
    SetControlVisibility(s + 272948 + i * 368, 0);
  SetControlVisibility(s + 0x42ff4, 0);
  SetControlVisibility(s + 0x43164, 0);
  if (*(int *)(s + 0x43e58) != -1)
    SetControlVisibility(s + 0x43b74, 0);
  for (int i = 0; i < 2; ++i)
    SetControlVisibility(s + 275524 + i * 368, 0);
  for (int i = 0; i < 2; ++i)
    SetControlVisibility(s + 276260 + i * 368, 0);
}
