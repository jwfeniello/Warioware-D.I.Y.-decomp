#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[];   /* a main binary block (layout unknown) */
void StopSoundEffect(u8 *, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
void ShowButtonStateAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int, int);
}

/* Press handler that leaves the screen (probably the category screen's
 * back button): fades out, then MAKERMATIC_CB_LEAVE returns to the
 * studio. */
extern "C" void LeaveMakerMatic(MakerMatic *scene, MakerMaticSprite *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
  MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_LEAVE);
  StopSoundEffect(scene->sounds[1], 16);
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
}
