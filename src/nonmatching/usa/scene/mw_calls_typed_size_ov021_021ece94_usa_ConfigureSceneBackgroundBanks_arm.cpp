/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneBackgroundBanks ov021_021ece94_usa_ConfigureSceneBackgroundBanks
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadScenePaletteData target_02007bac
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0ad0[],
    target_021a0ae4[], target_021a0af8[], target_021a0b34[], target_021a0b48[],
    target_021ed694[], target_021eef14[], target_021ff258[];
int GetSpriteShapeSizeIndex(int);
void LoadScenePaletteData(void *, void *, int, int, int),
    LoadSceneBackgroundCharData(int, void *, int, int),
    LoadTileResourceAt(void *, int, void *);
}

extern "C" void ConfigureSceneBackgroundBanks(u8 *scene) {
  (*(int *)(target_020c94f4 + 0x11C)) = 2;
  (*(int *)(target_020c94f4 + 0x120)) = 4;
  (*(int *)(target_020c94f4 + 0x124)) = 6;
  (*(int *)(target_020c94f4 + 0x128)) = 0xA;
  (*(int *)(target_020c94f4 + 0x118)) = 1;
  (*(int *)(target_020c94f4 + 0x244)) = 2;
  (*(int *)(target_020c94f4 + 0x248)) = 4;
  (*(int *)(target_020c94f4 + 0x24C)) = 6;
  (*(int *)(target_020c94f4 + 0x250)) = 0xA;
  (*(int *)(target_020c94f4 + 0x240)) = 1;
  (*(int *)(target_020c94f4 + 0x68)) = 0;
  (*(int *)(target_020c94f4 + 0x190)) = 0;
  (*(int *)(target_020c94f4 + 0x30)) = 7;
  (*(int *)(target_020c94f4 + 0x158)) = 7;
  (*(int *)(target_020c94f4 + 0x10)) =
      (int)((*(int *)(target_020c94f4 + 0x10)) | 2);
  (*(int *)(target_020c94f4 + 0x138)) =
      (int)((*(int *)(target_020c94f4 + 0x138)) | 2);
  LoadScenePaletteData((void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c),
                  target_021eef14, 0x40, 0, 0x20U);
  LoadScenePaletteData((void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c),
                  target_021eef14, 0x40, 0, 0x20U);
  LoadSceneBackgroundCharData(0x35, target_021ff258, 0, 1);
  LoadTileResourceAt(target_021a0ae4, 0, scene + 0x427C8);
  (*(signed char *)(target_021a0ad0 + 0x24)) = 1;
  LoadTileResourceAt(target_021a0b34, 0, scene + 0x4287C);
  (*(signed char *)(target_021a0ad0 + 0x74)) = 1;
  LoadScenePaletteData((void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c),
                  (*(void **)(target_021ed694 + 0x104)), 0, 0, 0x40U);
  LoadScenePaletteData((void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c),
                  (*(void **)(target_021ed694 + 0x17C)), 0, 0, 0x40U);
  LoadSceneBackgroundCharData(0x16, (*(void **)(target_021ed694 + 0x11C)), 0, 1);
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x42444);
  LoadSceneBackgroundCharData(0x26, (*(void **)(target_021ed694 + 0x134)), 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x424BC);
}