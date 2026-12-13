/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BlinkGameLengthFrame ov008_021e2724_usa_UpdateBlinkingRecordPanel
#define gNoCallback target_020bfc00
#define LoadTwoResources target_0200136c
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
#define LoadScreenTilemap target_02009380
#define CopyTilemap target_02008fe0
#define StartGameLengthDemo target_021e2464
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern char target_021e63a4[];   /* "Menu/Studio" */
extern char target_021e654c[];   /* "StudioBack1.NSCR" */
extern char target_021e6560[];   /* "StudioBack2.NSCR" */
extern SceneCallback gNoCallback;
void LoadTwoResources(char *), ConstructTilemap(BgLayer *), DestructTilemap(BgLayer *),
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
  LoadTwoResources(target_021e63a4);
  int phase = ((scene->lengthList.timer / TIMER_ONE) >> 2) & 1;
  BgLayer tilemap;
  ConstructTilemap(&tilemap);
  LoadScreenTilemap(&tilemap, phase ? target_021e654c : target_021e6560, 0, 0);
  CopyTilemap(&gSubBg0, 4, 4, &tilemap);
  if (scene->lengthList.timer / TIMER_ONE >= BLINK_FRAMES) {
    scene->lengthList.step = gNoCallback;
    StartGameLengthDemo(scene);
  }
  DestructTilemap(&tilemap);
}
