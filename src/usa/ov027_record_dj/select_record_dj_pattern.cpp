#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
extern "C" {
void SlideRecordDjDiscLabel(RecordDj *, int), HighlightRecordDjPattern(RecordDj *);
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
