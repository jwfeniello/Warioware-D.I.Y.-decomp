/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAlternatingBackgroundFrames ov021_021ea12c_usa_UpdateAlternatingBackgroundFrames
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gScreens[], gPalettes[], gBgLayers[],
    gMainBg1[], target_021a0af8[], gSubBg1[], target_021a0b48[];
extern void *target_021ed6b0[], *target_021ed6c0[], *target_021ed6f0[],
    *target_021ed770[];
int GetSpriteShapeSizeIndex(int), _s32_div_f(int, int);
void LoadPaletteFromMemory(void *, void *, int, int, int),
    LoadSceneBackgroundCharData(int, void *, int, int),
    LoadTileResourceAt(void *, int, void *), SetControlVisibility(void *, int);
}

extern "C" void
UpdateAlternatingBackgroundFrames(u8 *scene, int timer) {
  int frame;
  int offset;
  int phase;

  frame = timer >> 0xC;
  if (frame < 0xF) {
    phase = 0;
  } else if (frame < 0x16) {
    phase = 1;
  } else if (frame < 0x1D) {
    phase = 2;
  } else if (frame < 0x24) {
    phase = 3;
  } else if (frame < 0x2C) {
    phase = 2;
  } else if (frame < 0x34) {
    phase = 3;
  } else if (frame < 0x3C) {
    phase = 2;
  } else if (frame < 0x44) {
    phase = 3;
  } else if (frame < 0x4B) {
    phase = 2;
  } else if (frame < 0x52) {
    phase = 1;
  } else {
    phase = 0;
  }
  LoadPaletteFromMemory((void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + gPalettes),
                  target_021ed6b0[phase], 0, 0, 0x40U);
  LoadPaletteFromMemory((void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + gPalettes),
                  target_021ed6f0[phase], 0, 0, 0x40U);
  LoadSceneBackgroundCharData(0x16, target_021ed770[phase], 0, 1);
  offset = phase * 0x14;
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x42534 + offset);
  LoadSceneBackgroundCharData(0x26, target_021ed6c0[phase], 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x42584 + offset);
  if (frame > 0x64) {
    (*(int *)(gScreens + 0x10)) =
        (int)((*(int *)(gScreens + 0x10)) | 2);
    if (frame > 0x67) {
      LoadTileResourceAt(gMainBg1, 0, scene + 0x42778);
    } else {
      LoadTileResourceAt(gMainBg1, 0, scene + 0x42764);
    }
    (*(signed char *)(gBgLayers + 0x24)) = 1;
  }
  if (frame <= 0x5C) {
    return;
  }
  (*(int *)(gScreens + 0x138)) =
      (int)((*(int *)(gScreens + 0x138)) | 2);
  if (frame > 0x62) {
    LoadTileResourceAt(gSubBg1, 0, scene + 0x4287C);
  } else if (frame > 0x5F) {
    LoadTileResourceAt(gSubBg1, 0, scene + 0x42868);
  } else {
    LoadTileResourceAt(gSubBg1, 0, scene + 0x42854);
  }
  (*(signed char *)(gBgLayers + 0x74)) = 1;
}
