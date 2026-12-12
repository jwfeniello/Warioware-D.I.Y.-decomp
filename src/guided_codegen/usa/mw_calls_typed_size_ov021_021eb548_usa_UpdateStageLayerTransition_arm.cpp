/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStageLayerTransition ov021_021eb548_usa_UpdateStageLayerTransition
#define SetControlVisibility target_0200ea20
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define StartSceneSpriteRandomMove target_021ece3c
#define CopyTilesWithDefault target_01ff87cc
#define CopyTilemapRectangle target_0200906c
#define _s32_div_f target_020b3f68
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetLayerBlendAlpha target_021ed220
#define SetStageLayerBlendLevel target_021ed250
#define PlaySoundEffectAlt target_02005bb0
#define ApplySpriteIfEnabled target_02005b84
#define SetSpriteAnimParams target_020118bc
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadPaletteFromBuffer target_02007b0c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_021ee15c[], target_021a0a6c[], target_021eee54[],
    target_021ee248[];
int GetSpriteShapeSizeIndex(int);
void LoadTwoResources(void *), PlaySoundEffectAlt(void *, int),
    ApplySpriteIfEnabled(void *, int), SetSpriteAnimParams(void *, int, int, int),
    SetSpriteAnimationIndex(void *, int), AttachChildToVector_02010eb0(void *, void *),
    LoadPaletteFromBuffer(void *, void *, int), LoadSceneResourceDefault(void *, void *, int);
}
extern "C" {
extern int target_020c0b70;
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
void StartSceneSpriteRandomMove(void *), SetLayerBlendAlpha(void *, int),
    SetStageLayerBlendLevel(void *, int), SetControlVisibility(void *, int),
    CopyTilesWithDefault(void *, int, int),
    CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
int _s32_div_f(int, int);
}
struct WidgetPosition {
  short x, y;
};
static inline void place(WidgetPosition *w, short x, short y) {
  w->x = x;
  w->y = y;
}

template <class A0, class A1, class A2>
inline void updatePalette(const A0 &v0, A1 v1, A2 v2) {
  LoadSceneResourceDefault(v0, v1, v2);
}

extern "C" void UpdateStageLayerTransition(u8 *scene,
                                                              int timer) {
  short y;
  int frame;
  int i;
  int elapsed;
  int elapsed2;

  frame = timer >> 0xC;
  if (frame < 0xAB) {
    if (((*(u8 *)(scene + 0x4619C)) == 0) &&
        (frame >= (int)(0x96 - _s32_div_f(0xB40, target_020c0b70)))) {
      StartSceneSpriteRandomMove(scene);
    }
    if (frame > 0x96) {
      elapsed = frame - 0x96;
      SetLayerBlendAlpha(scene, (elapsed / 2) + 6);
    }
  } else {
    if ((*(u8 *)(scene + 0x4619D)) == 0) {
      SetControlVisibility(scene + 0x2704, 0);
      (*(int *)(target_020c94f4 + 0x10)) =
          (int)((*(int *)(target_020c94f4 + 0x10)) & ~2);
      (*(int *)(target_020c94f4 + 0x138)) =
          (int)((*(int *)(target_020c94f4 + 0x138)) & ~2);
      LoadTwoResources(target_021ee15c);
      LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + target_021a0a6c,
                      target_021ee248, 0);
      updatePalette((0xC * GetSpriteShapeSizeIndex(0x24)) + target_021a0a6c,
                         target_021ee248, 0);
      CopyTilesWithDefault(scene + 0x423A4, 0x16, 0);
      CopyTilemapRectangle(target_021a0af8, 0, 0, 0x20U, 0x18U, scene + 0x42430, 0,
                      0x19);
      CopyTilesWithDefault(scene + 0x423A4, 0x26, 0);
      CopyTilemapRectangle(target_021a0b48, 0, 0, 0x20U, 0x18U, scene + 0x42430, 0,
                      0);
      SetControlVisibility(scene + 0x44DF8, 1);
      SetSpriteAnimationIndex(scene + 0x44D50, 9);
      (*(volatile short *)(scene + 0x44C9C)) = 0x80;
      (*(volatile short *)(scene + 0x44C9E)) = 0x4D;
      SetControlVisibility(scene + 0x44C88, 0);
      i = 0;
      do {
        SetControlVisibility((void *)((i * 0x170) + (scene + 0x43138)), 0);
        i += 1;
      } while (i < 3);
      SetControlVisibility(scene + 0x44B18, 0);
      (*(u8 *)(scene + 0x4619D)) = 1U;
    }
    elapsed2 = frame - 0xAB;
    SetStageLayerBlendLevel(scene, (elapsed2 / 2) - 0x10);
    if (frame >= 0x10) {
      SetControlVisibility(scene + 0x44C88, 1);
      y = (*(short *)(scene + 0x44C9E)) + 3;
      if ((int)y > 0xD9) {
        y = 0xD9;
      }
      (*(short *)(scene + 0x44C9E)) = y;
    }
  }
  if (((*(u8 *)(scene + 0x4619C)) == 0) &&
      (frame >= (int)(0xF0 - _s32_div_f(0xB40, target_020c0b70)))) {
    StartSceneSpriteRandomMove(scene);
  }
}