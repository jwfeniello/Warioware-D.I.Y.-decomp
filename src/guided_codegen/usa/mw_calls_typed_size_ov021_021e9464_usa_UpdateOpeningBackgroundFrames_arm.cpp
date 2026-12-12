/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateOpeningBackgroundFrames ov021_021e9464_usa_UpdateOpeningBackgroundFrames
#define LoadTileResourceAt target_02008fac
#define GetSpriteShapeSizeIndex target_02007eb0
#define _s32_div_f target_020b3f68
#define LoadScenePaletteData target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0ad0[],
    target_021a0ae4[], target_021a0af8[], target_021a0b34[], target_021a0b48[];
extern void *target_021ed798[], *target_021ed7b0[], *target_021ed7c8[],
    *target_021ed810[];
int GetSpriteShapeSizeIndex(int), _s32_div_f(int, int);
void LoadScenePaletteData(void *, void *, int, int, int),
    LoadSceneBackgroundCharData(int, void *, int, int),
    LoadTileResourceAt(void *, int, void *), SetControlVisibility(void *, int);
}

extern "C" void UpdateOpeningBackgroundFrames(u8 *scene,
                                                                 int timer) {
  int frame;
  int offset;
  int bottom;
  int i;
  int phase;

  frame = timer >> 0xC;
  if (frame >= 0x1E) {
    phase = 5;
  } else {
    phase = _s32_div_f(frame, 5);
  }
  if (phase == 5) {
    i = 0;
    do {
      SetControlVisibility((void *)((i * 0x170) + (scene + 0x43138)), 1);
      i += 1;
    } while (i < 3);
  }
  LoadScenePaletteData((void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c),
                  target_021ed798[phase], 0, 0, 0x40U);
  LoadScenePaletteData((void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c),
                  target_021ed810[phase], 0, 0, 0x40U);
  LoadSceneBackgroundCharData(0x16, target_021ed7b0[phase], 0, 1);
  offset = phase * 0x14;
  LoadTileResourceAt(target_021a0af8, 0, scene + 0x42444 + offset);
  LoadSceneBackgroundCharData(0x26, target_021ed7c8[phase], 0, 1);
  LoadTileResourceAt(target_021a0b48, 0, scene + 0x424BC + offset);
  if (frame < 0x1E) {
    phase = _s32_div_f(frame, 5);
  } else if (frame >= 0x71) {
    (*(int *)(target_020c94f4 + 0x10)) =
        (int)((*(int *)(target_020c94f4 + 0x10)) & ~2);
  } else {
    phase = 0;
  }
  LoadTileResourceAt(target_021a0ae4, 0,
                  (void *)((phase * 0x14) + (scene + 0x427DC)));
  bottom = 1;
  (*(signed char *)(target_021a0ad0 + 0x24)) = 1;
  if (frame < 0x71) {
    bottom = 2;
  } else if (frame >= 0x74) {
    bottom = 0;
  }
  LoadTileResourceAt(target_021a0b34, 0,
                  (void *)((bottom * 0x14) + (scene + 0x42854)));
  (*(signed char *)(target_021a0ad0 + 0x74)) = 1;
}
