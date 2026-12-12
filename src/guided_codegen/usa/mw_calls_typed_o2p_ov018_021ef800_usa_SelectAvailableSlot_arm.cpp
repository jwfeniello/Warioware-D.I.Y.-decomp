/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAvailableSlot ov018_021ef800_usa_SelectAvailableSlot
#define gMusicSong target_021a2c1c
#define IsPatternInUse target_021ed3c8
#define SetArrangementMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define MoveArrangementPlaybackToSlot target_021f6550
#define InitTempoTiming target_020346e8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicSong;
void SetArrangementMode(ArrangementScene *, int), SelectArrangementSlot(ArrangementScene *, int, int),
    MoveArrangementPlaybackToSlot(ArrangementScene *, int), InitTempoTiming(MusicTiming *, int);
int IsPatternInUse(MusicSong *, int);
}

/* Switches to ARRANGE_BAR_SELECTED and selects the first slot whose pattern
 * is blank (IsPatternInUse returns 0 only for a blank
 * pattern): selects the slot and its pattern and moves the playback timing
 * to the slot's first step. Then clears bit 7 of flags58. */
extern "C" void SelectAvailableSlot(ArrangementScene *scene) {
  SetArrangementMode(scene, ARRANGE_BAR_SELECTED);
  /* gMusicSong is re-read through a volatile access; a plain read compiles
   * differently. */
  for (int slot = 0; slot < (u8)(*(MusicSong *volatile *)&gMusicSong)->pattern_slots; slot++) {
    if (!IsPatternInUse(gMusicSong, slot)) {
      SelectArrangementSlot(scene, slot, 0);
      MoveArrangementPlaybackToSlot(scene, slot);
      InitTempoTiming(&scene->timing, slot * MUSIC_STEPS);
      break;
    }
  }
  scene->flags58 &= ~0x80;
}
