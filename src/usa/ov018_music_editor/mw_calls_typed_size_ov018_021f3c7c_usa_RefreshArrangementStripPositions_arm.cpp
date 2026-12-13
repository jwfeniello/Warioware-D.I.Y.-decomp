/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementStripPositions ov018_021f3c7c_usa_RefreshArrangementStripPositions
#define SetControlVisibility target_0200ea20
#define GetArrangementBarY target_021f44b0
#define IsArrangementModeAtMost2 target_021f79a0
#define gMusicSong target_021a2c1c
#define gArrangementLayout target_0220b5dc
#define IsArrangementHighlighting target_021f7928
#define SetArrangementStripSpritePosition target_021f4464
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicSong;
extern const ArrangementLayout gArrangementLayout[];
int IsArrangementHighlighting(ArrangementScene *), IsArrangementModeAtMost2(ArrangementScene *);
short GetArrangementBarY(ArrangementScene *, int);
void SetControlVisibility(void *, int),
    SetArrangementStripSpritePosition(ArrangementScene *, int, short, short);
}

/* Hides songSettingsList, listA834 and (outside modes 0-2) the time digits in
 * ARRANGE_HIGHLIGHTING, and shows them otherwise. Then, for every slot,
 * puts the slot cell widgets[slot] 20 px above its bar (GetArrangementBarY
 * returns the bar's y) and moves the slot's strip sprite to the bar. */
extern "C" void RefreshArrangementStripPositions(ArrangementScene *scene) {
  if (IsArrangementHighlighting(scene)) {
    SetControlVisibility(&scene->songSettingsList, 0);
    SetControlVisibility(&scene->listA834, 0);
    if (!IsArrangementModeAtMost2(scene))
      SetControlVisibility(&scene->timeDigitList, 0);
  } else {
    SetControlVisibility(&scene->songSettingsList, 1);
    SetControlVisibility(&scene->listA834, 1);
    if (!IsArrangementModeAtMost2(scene))
      SetControlVisibility(&scene->timeDigitList, 1);
  }
  /* (u8): retail reads the slot count unsigned. */
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    scene->widgets[slot].y = GetArrangementBarY(scene, slot) - 20;
    short y = GetArrangementBarY(scene, slot);
    SetArrangementStripSpritePosition(scene, slot,
                                      gArrangementLayout[ARRANGE_SLOT_WIDGETS + slot].x, y);
  }
}
