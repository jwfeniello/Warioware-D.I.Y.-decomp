#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern char str_Menu_Studio[];   /* "Menu/Studio" */
extern char str_StudioBack1_NSCR[];   /* "StudioBack1.NSCR" */
extern char str_StudioBack2_NSCR[];   /* "StudioBack2.NSCR" */
extern SceneCallback gNoCallback;
void SetRomDirectory(char *), ConstructTilemap(BgLayer *), DestructTilemap(BgLayer *),
    LoadScreenTilemap(BgLayer *, char *, int, int),
    CopyTilemap(BgLayer *, int, int, BgLayer *), StartGameLengthDemo(MakerMatic *);
}
#define BLINK_FRAMES 30
#define TIMER_ONE 4096                 /* SceneList.timer is in 20.12 frames */

/* The length list's step after an option was chosen
 * (MAKERMATIC_CB_LENGTH_BLINK): sub BG0's frame alternates between
 * StudioBack1 and StudioBack2 every 4 frames; after 30 frames the step
 * stops and the demonstration starts again. */
extern "C" void BlinkGameLengthFrame(MakerMatic *scene) {
  SetRomDirectory(str_Menu_Studio);
  int phase = ((scene->lengthList.timer / TIMER_ONE) >> 2) & 1;
  BgLayer tilemap;
  ConstructTilemap(&tilemap);
  LoadScreenTilemap(&tilemap, phase ? str_StudioBack1_NSCR : str_StudioBack2_NSCR, 0, 0);
  CopyTilemap(&gSubBg0, 4, 4, &tilemap);
  if (scene->lengthList.timer / TIMER_ONE >= BLINK_FRAMES) {
    scene->lengthList.step = gNoCallback;
    StartGameLengthDemo(scene);
  }
  DestructTilemap(&tilemap);
}
