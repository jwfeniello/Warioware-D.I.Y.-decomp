/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneBackgroundLayers ov026_021e96bc_usa_LoadSceneBackgroundLayers
#define gPalettes target_021a0a6c
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadTwoResources target_0200136c
/* NAMES END */
typedef unsigned char u8;
struct Palette {
  u8 data[12];
};
extern "C" {
extern Palette gPalettes[];
extern u8 target_021eda88[], target_021edab8[], target_021a0af8[],
    target_021a0b48[];
extern int target_021ed4f4[], target_021ed59c[];
void LoadTwoResources(u8 *), LoadSceneResourceDefault(Palette *, u8 *, int),
    LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
int GetSpriteShapeSizeIndex(int);
}

extern "C" void LoadSceneBackgroundLayers(u8 *s) {
  LoadTwoResources(target_021eda88);
  LoadSceneResourceDefault(gPalettes + GetSpriteShapeSizeIndex(20), target_021edab8, 0);
  LoadSceneResourceDefault(gPalettes + GetSpriteShapeSizeIndex(36), target_021edab8, 0);
  LoadSceneBackgroundCharData(
      22, *(int *)((u8 *)target_021ed4f4 + *(int *)(s + 0x43e54) * 28), 0, 1);
  LoadTileResourceAt(target_021a0af8, 0, s + 0x42334);
  LoadSceneBackgroundCharData(
      38, *(int *)((u8 *)target_021ed59c + *(int *)(s + 0x43e54) * 36), 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, s + 0x423c0);
}
