/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_PrepareSession ov021_021e90e4_usa_ReloadSceneResources
#define LoadTileResourceAt target_02008fac
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
/* NAMES END */

typedef unsigned char u8;
struct SpriteList {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void remove(u8 *);
};
struct Resources {
  int ids[96];
};
extern "C" {
extern Resources target_021ed694;
extern u8 gPalettes[], target_021a0af8[], target_021a0b48[],
    gMainBg1[], gSubBg1[];
int GetSpriteShapeSizeIndex(int);
void ReleaseImageBuffer(u8 *), ReleaseTileBuffer(u8 *), target_021ec50c(u8 *),
    LoadPaletteFromMemory(u8 *, int, int, int, int),
    LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(u8 *, int, u8 *);
}
extern "C" void MonaStage_PrepareSession(u8 *scene) {
  for (int i = 0; i < 6; i++)
    ((SpriteList *)(scene + 0x2704))->remove(scene + 0x42898 + i * 0x170);
  for (int i = 0; i < 3; i++) {
    ReleaseImageBuffer(scene + 0x4232c + i * 40);
    ReleaseTileBuffer(scene + 0x423f4 + i * 20);
  }
  target_021ec50c(scene);
  LoadPaletteFromMemory(gPalettes + GetSpriteShapeSizeIndex(20) * 12,
                  target_021ed694.ids[65], 0, 0, 64);
  LoadPaletteFromMemory(gPalettes + GetSpriteShapeSizeIndex(36) * 12,
                  target_021ed694.ids[95], 0, 0, 64);
  LoadSceneBackgroundCharData(22, target_021ed694.ids[71], 0, 1);
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x42444);
  LoadSceneBackgroundCharData(38, target_021ed694.ids[77], 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x424bc);
  LoadTileResourceAt(gMainBg1, 0, scene + 0x427dc);
  LoadTileResourceAt(gSubBg1, 0, scene + 0x4287c);
}
