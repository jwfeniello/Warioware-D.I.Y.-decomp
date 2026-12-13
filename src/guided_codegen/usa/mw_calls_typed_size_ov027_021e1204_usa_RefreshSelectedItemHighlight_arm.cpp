/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HighlightRecordDjPattern ov027_021e1204_usa_RefreshSelectedItemHighlight
#define SetEntryAnimation target_02011960
#define ClearMotion target_0200d814
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/record_dj.h"
extern "C" {
void ClearMotion(void *), SetEntryAnimation(void *, int, int);
}

/* Highlights the button of the pattern playing (animation 1) and shows the
 * other pattern buttons of the song normal (animation 0), restarting each
 * one's motion. */
extern "C" void HighlightRecordDjPattern(RecordDj *dj) {
  for (int i = 0; i < RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.pattern_count); i++) {
    RecordDjSprite *button = &dj->patternButtons[i];
    ClearMotion(button->motion);
    if (i == dj->pattern)
      SetEntryAnimation(button, 0, 1);
    else
      SetEntryAnimation(button, 0, 0);
  }
}
