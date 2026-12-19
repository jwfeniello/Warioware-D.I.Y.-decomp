/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnCommand ov025_021ead90_usa_PrepareSceneTransition
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
/* NAMES END */

typedef unsigned char u8;
struct Display {
  u8 p[16];
  unsigned primary;
  u8 p2[0xa8];
  int scroll1;
  u8 p3[0x78];
  unsigned secondary;
  u8 p4[0xa8];
  int scroll2;
};
struct Resources {
  int ids[64];
};
extern "C" {
extern Resources target_021efd88;
extern Display gScreens;
extern u8 gPalettes[], target_021f0b30[], target_021f0bac[],
    target_021a0af8[], target_021a0b48[];
int GetSpriteShapeSizeIndex(int);
void LoadPaletteFromBuffer(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void NineVoltStage_OnCommand(u8 *scene) {
  gScreens.primary |= 4;
  gScreens.secondary |= 4;
  gScreens.scroll1 = 0;
  gScreens.scroll2 = 0;
  LoadPaletteFromBuffer(gPalettes + 12 * GetSpriteShapeSizeIndex(20), target_021f0b30,
                  0);
  LoadPaletteFromBuffer(gPalettes + 12 * GetSpriteShapeSizeIndex(36), target_021f0bac,
                  0);
  LoadSceneBackgroundCharData(22, target_021efd88.ids[40], 0, 1);
  if (scene[0x44fe0])
    LoadTileResourceAt(target_021a0af8, 0, scene + 0x4259c);
  else
    LoadTileResourceAt(target_021a0af8, 0, scene + 0x4240c);
  LoadSceneBackgroundCharData(38, target_021efd88.ids[60], 0, 1);
  if (scene[0x44fe0])
    LoadTileResourceAt(target_021a0b48, 0, scene + 0x42664);
  else
    LoadTileResourceAt(target_021a0b48, 0, scene + 0x424d4);
  for (int i = 0; i < 3; i++)
    SetControlVisibility(scene + 0x4290c + i * 0x170, 0);
  SetControlVisibility(scene + 0x42d5c, 0);
  SetControlVisibility(scene + 0x43a4c, 0);
  SetControlVisibility(scene + 0x43bbc, 0);
  SetControlVisibility(scene + 0x42ecc, 0);
  SetControlVisibility(scene + 0x4303c, 0);
  SetControlVisibility(scene + 0x431ac, 0);
  SetControlVisibility(scene + 0x4331c, 0);
  SetControlVisibility(scene + 0x4348c, 0);
  SetControlVisibility(scene + 0x435fc, 0);
  scene[0x44fe1] = 0;
  scene[0x44fed] = 0;
}
