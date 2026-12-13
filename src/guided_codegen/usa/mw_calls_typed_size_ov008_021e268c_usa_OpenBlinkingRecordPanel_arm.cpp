/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndGameLengthDemo ov008_021e268c_usa_OpenBlinkingRecordPanel
#define LoadTwoResources target_0200136c
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
#define LoadScreenTilemap target_02009380
#define CopyTilemap target_02008fe0
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern char target_021e63a4[];   /* "Menu/Studio" */
extern char target_021e6538[];   /* "StudioBack3.NSCR" */
void LoadTwoResources(char *), ConstructTilemap(BgLayer *), DestructTilemap(BgLayer *),
    LoadScreenTilemap(BgLayer *, char *, int, int),
    CopyTilemap(BgLayer *, int, int, BgLayer *), RestartControlAnimation(SceneList *, int);
}
#define DEMO_END_FRAMES 30

/* The length demonstration's last step (MAKERMATIC_CB_LENGTH_DEMO_END):
 * copies StudioBack3's frame onto sub BG0 and waits 30 frames, then starts
 * the demonstration again (MAKERMATIC_CB_LENGTH_DEMO). */
extern "C" void EndGameLengthDemo(MakerMatic *scene) {
  LoadTwoResources(target_021e63a4);
  BgLayer tilemap;
  ConstructTilemap(&tilemap);
  LoadScreenTilemap(&tilemap, target_021e6538, 0, 0);
  CopyTilemap(&gSubBg0, 4, 4, &tilemap);
  RestartControlAnimation(&scene->lengthList, DEMO_END_FRAMES);
  MAKERMATIC_SET_CALLBACK(scene->lengthList.done, MAKERMATIC_CB_LENGTH_DEMO);
  DestructTilemap(&tilemap);
}
