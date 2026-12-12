/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSceneSpritePositions ov024_021ee330_usa_InitializeSceneSpritePositions
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSceneActorPairPosition target_021ef748
#define ApplySpriteIfEnabled target_02005b84
/* NAMES END */

typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    SetSceneActorPairPosition(u8 *, int), ApplySpriteIfEnabled(u8 *, int);
}
extern "C" void InitializeSceneSpritePositions(u8 *scene) {
  SetControlVisibility(scene + 0x2704, 1);
  SetControlVisibility(scene + 0x431b8, 0);
  SetSpriteAnimationIndex(scene + 0x433f0, 8);
  SetSpriteAnimationIndex(scene + 0x43560, 8);
  SetControlVisibility(scene + 0x43328, 1);
  SetControlVisibility(scene + 0x43498, 1);
  *(int *)(scene + 0x44754) = 114 << 12;
  SetSceneActorPairPosition(scene, *(int *)(scene + 0x44754) >> 12);
  SetSpriteAnimationIndex(scene + 0x44530, 15);
  *(short *)(scene + 0x4447c) = 128;
  *(short *)(scene + 0x4447e) = 288;
  SetControlVisibility(scene + 0x44468, 0);
  ApplySpriteIfEnabled(scene + 0x411c8, 0x1fe);
}
