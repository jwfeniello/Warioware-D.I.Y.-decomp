/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneSpriteFrames_021eaa18 ov026_021eaa18_usa_SetSceneSpriteFrames
#define ApplySpriteIfEnabled target_02005b84
#define SetSpriteAnimationIndex target_0200aa2c
#define IsSceneEnabled target_02039dbc
#define ShowSceneActorsAndBackgrounds target_021ebcac
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec988[], target_021ec91c[], target_021ec970[],
    target_021ec9dc[], target_021eca0c[];
int IsSceneEnabled();
void ApplySpriteIfEnabled(u8 *, int);
void ShowSceneActorsAndBackgrounds(u8 *);
}
extern "C" void SetSceneSpriteFrames_021eaa18(u8 *scene) {
  if (IsSceneEnabled()) {
    switch (*(int *)(scene + 0x43e58)) {
    case 2:
      ApplySpriteIfEnabled(scene + 0x411c8, 462);
      break;
    case 0:
      ApplySpriteIfEnabled(scene + 0x411c8, 470);
      break;
    case 1:
      ApplySpriteIfEnabled(scene + 0x411c8, 478);
      break;
    default:
      ApplySpriteIfEnabled(scene + 0x411c8, 462);
      break;
    }
  }
  ShowSceneActorsAndBackgrounds(scene);
  for (int i = 0; i < *(int *)(scene + 0x411f4); i++)
    SetSpriteAnimationIndex(((SceneSprite *)(scene + 0x42a34))[i].animation,
                    (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
  SetSpriteAnimationIndex(scene + 0x430bc, target_021ec988[*(int *)(scene + 0x43e54)]);
  SetSpriteAnimationIndex(scene + 0x4350c, target_021ec91c[*(int *)(scene + 0x43e54)]);
  SetSpriteAnimationIndex(scene + 0x4367c, target_021ec970[*(int *)(scene + 0x43e54)]);
  for (int i = 0; i < 2; ++i)
    SetSpriteAnimationIndex(((SceneSprite *)(scene + 0x43724))[i].animation,
                    (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 3));
  *(int *)(scene + 0x43e60) = 0;
}
