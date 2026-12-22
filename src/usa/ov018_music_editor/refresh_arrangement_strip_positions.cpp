typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_graphics.h"
extern "C" {
extern MusicSong *gMusicSong;
extern const ArrangementLayout gArrangementLayout[];
int IsArrangementHighlighting(ArrangementScene *), IsArrangementModeAtMost2(ArrangementScene *);
short GetArrangementBarY(ArrangementScene *, int);
void PlaceArrangementBar(ArrangementScene *, int, short, short);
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
    PlaceArrangementBar(scene, slot,
                                      gArrangementLayout[ARRANGE_SLOT_WIDGETS + slot].x, y);
  }
}
