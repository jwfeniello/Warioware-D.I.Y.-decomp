/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPatternMarker ov018_021f39e0_usa_UpdateSoundPatternMarker
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define gArrangementHighlightedSlot target_021a2bf4
#define IsArrangementHighlighting target_021f7928
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicSong;
extern int gArrangementHighlightedSlot; /* highlighted slot in ARRANGE_HIGHLIGHTING */
int IsArrangementHighlighting(ArrangementScene *);
void SetControlVisibility(MusicWidget *, int);
}

#define PATTERN_STRIP_WIDTH 192 /* pixels per pattern in the scrolling strip */

/* Shows the marker after the song's last pattern in the scrolling strip
 * (widgetsCE94[6]; widgetsCE94[7] stays hidden) and sets its x: 192 px
 * per pattern from 32, less the scrolled distance (shownTime / 240), plus
 * widgetsCE94[8].x - 31; in ARRANGE_HIGHLIGHTING relative to the
 * highlighted slot. Both are hidden in ARRANGE_PLAYING and
 * ARRANGE_HIGHLIGHTING and when all MUSIC_PATTERNS slots are used. */
extern "C" void UpdateSoundPatternMarker(ArrangementScene *scene) {
  int mode = scene->mode;
  /* The (u8) casts match retail, which reads the count unsigned. */
  if (mode == ARRANGE_PLAYING || mode == ARRANGE_HIGHLIGHTING ||
      (u8)gMusicSong->pattern_count == MUSIC_PATTERNS) {
    SetControlVisibility(&scene->widgetsCE94[6], 0);
    SetControlVisibility(&scene->widgetsCE94[7], 0);
    return;
  }
  SetControlVisibility(&scene->widgetsCE94[6], 1);
  SetControlVisibility(&scene->widgetsCE94[7], 0);
  int offset = scene->widgetsCE94[8].x - 31;
  if (IsArrangementHighlighting(scene)) {
    scene->widgetsCE94[6].x =
        32 + PATTERN_STRIP_WIDTH * ((u8)gMusicSong->pattern_count - gArrangementHighlightedSlot);
    SetControlVisibility(&scene->widgetsCE94[7], 0);
  } else {
    int scroll = scene->shownTime / 240;
    scene->widgetsCE94[6].x =
        offset + ((u8)gMusicSong->pattern_count * PATTERN_STRIP_WIDTH + 32 -
                  ((scroll * PATTERN_STRIP_WIDTH) >> 12));
  }
}
