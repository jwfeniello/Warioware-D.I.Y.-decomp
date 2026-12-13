/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveMakerMatic ov008_021e0474_usa_ResetSceneControls
#define PlaySoundEffectAlt target_02005bb0
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[];   /* a main binary block (layout unknown) */
void PlaySoundEffectAlt(u8 *, int);
void ShowControlWithParams(SceneFade *, int, int, int, int);
void ActivateButtonAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int, int);
}

/* Press handler that leaves the screen (probably the category screen's
 * back button): fades out, then MAKERMATIC_CB_LEAVE returns to the
 * studio. */
extern "C" void LeaveMakerMatic(MakerMatic *scene, MakerMaticSprite *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
  MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_LEAVE);
  PlaySoundEffectAlt(scene->sounds[1], 16);
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
}
