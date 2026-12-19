/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndGameLengthDemo ov008_021e268c_usa_OpenBlinkingRecordPanel
#define str_Menu_Studio target_021e63a4
#define str_StudioBack3_NSCR target_021e6538
#define SetRomDirectory target_0200136c
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
#define LoadScreenTilemap target_02009380
#define CopyTilemap target_02008fe0
#define StartMotionDelay target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern char str_Menu_Studio[];   /* "Menu/Studio" */
extern char str_StudioBack3_NSCR[];   /* "StudioBack3.NSCR" */
void SetRomDirectory(char *), ConstructTilemap(BgLayer *), DestructTilemap(BgLayer *),
    LoadScreenTilemap(BgLayer *, char *, int, int),
    CopyTilemap(BgLayer *, int, int, BgLayer *), StartMotionDelay(SceneList *, int);
}
#define DEMO_END_FRAMES 30

/* The length demonstration's last step (MAKERMATIC_CB_LENGTH_DEMO_END):
 * copies StudioBack3's frame onto sub BG0 and waits 30 frames, then starts
 * the demonstration again (MAKERMATIC_CB_LENGTH_DEMO). */
extern "C" void EndGameLengthDemo(MakerMatic *scene) {
  SetRomDirectory(str_Menu_Studio);
  BgLayer tilemap;
  ConstructTilemap(&tilemap);
  LoadScreenTilemap(&tilemap, str_StudioBack3_NSCR, 0, 0);
  CopyTilemap(&gSubBg0, 4, 4, &tilemap);
  StartMotionDelay(&scene->lengthList, DEMO_END_FRAMES);
  MAKERMATIC_SET_CALLBACK(scene->lengthList.done, MAKERMATIC_CB_LENGTH_DEMO);
  DestructTilemap(&tilemap);
}
