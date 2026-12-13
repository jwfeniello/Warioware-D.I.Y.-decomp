/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordDjPattern ov027_021df8e0_usa_SelectNextSceneItem
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define SlideRecordDjDiscLabel target_021e1030
#define HighlightRecordDjPattern target_021e1204
/* NAMES END */
#include "wwdiy/record_dj.h"
extern "C" {
void SetEntryAnimation(void *, int, int), InitTempoTiming(MusicTiming *, int),
    SlideRecordDjDiscLabel(RecordDj *, int), HighlightRecordDjPattern(RecordDj *);
}

/* Press handler of the pattern buttons: the playback jumps to the start of
 * the pattern pressed, with the one after it (or the first) next. The loop
 * button is turned off. The disc label and the highlight follow. */
extern "C" void SelectRecordDjPattern(RecordDj *dj, RecordDjSprite *button) {
  int index = button->id;
  if (dj->loopPattern) {
    SetEntryAnimation(&dj->controls[RECORD_DJ_LOOP], 0, 2);
    dj->loopPattern = 0;
  }
  dj->pattern = index;
  dj->nextPattern = index + 1;
  if (dj->nextPattern >= RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.pattern_count))
    dj->nextPattern = 0;
  InitTempoTiming(&dj->timing, dj->pattern * MUSIC_STEPS);
  SlideRecordDjDiscLabel(dj, dj->pattern);
  HighlightRecordDjPattern(dj);
}
