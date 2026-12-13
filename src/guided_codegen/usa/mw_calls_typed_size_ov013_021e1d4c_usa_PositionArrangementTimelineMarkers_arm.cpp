/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionArrangementTimelineMarkers ov013_021e1d4c_usa_PositionArrangementTimelineMarkers
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/record_home.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
}

/* Places the playhead and the marker at the playback position on the
 * timeline: two rows of 12 patterns, 236 pixels wide from x 10; a song of
 * more than 12 patterns moves to the second row after the first 12. */
extern "C" void PositionArrangementTimelineMarkers(RecordHome *home) {
  short x = 0;
  short y = 0;
  int position = home->timing.position;
  if ((u8)((RecordFile *)gSaveManagerHigh.writeRecord)->song.pattern_count >= HOME_ROW_PATTERNS + 1
      && position >= HOME_ROW_TIME)
    y += HOME_ROW_HEIGHT;
  x += (long long)(position % HOME_ROW_TIME) * HOME_ROW_WIDTH / (unsigned long long)HOME_ROW_TIME;
  x += HOME_ROW_LEFT;
  home->topSprites[HOME_TOP_MARKER].x = x;
  home->topSprites[HOME_TOP_MARKER].y = y + HOME_MARKER_Y;
  home->topSprites[HOME_TOP_PLAYHEAD].x = x;
  home->topSprites[HOME_TOP_PLAYHEAD].y = y + HOME_PLAYHEAD_Y;
}
