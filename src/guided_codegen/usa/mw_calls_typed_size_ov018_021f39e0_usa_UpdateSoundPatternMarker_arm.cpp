/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPatternMarker ov018_021f39e0_usa_UpdateSoundPatternMarker
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define IsArrangementMode5 target_021f7928
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicSong;
extern int target_021a2bf4; /* highlighted slot while in mode 5 */
int IsArrangementMode5(u8 *);
void SetControlVisibility(u8 *, int);
}
/* Editor fields by offset. */
#define ARRANGEMENT_MODE (*(int *)(editor + 0x1c5cc))
#define SHOWN_TIME (*(int *)(editor + 0x1c600)) /* playback time the scrolling view shows */

/* Shows the marker after the song's last pattern (widget at 0xd734) and sets
 * its x position (short at 0xd748): 192 per pattern, minus the scrolled
 * distance, or relative to the highlighted slot in mode 5. The marker is hidden in modes
 * 1 and 5 and when all MUSIC_PATTERNS slots are used. */
extern "C" void UpdateSoundPatternMarker(u8 *editor) {
  int mode = ARRANGEMENT_MODE;
  /* The (u8) casts match retail, which reads the count unsigned. */
  if (mode == 1 || mode == 5 || (u8)gMusicSong->pattern_count == MUSIC_PATTERNS) {
    SetControlVisibility(editor + 0xd734, 0);
    SetControlVisibility(editor + 0xd8a4, 0);
    return;
  }
  SetControlVisibility(editor + 0xd734, 1);
  SetControlVisibility(editor + 0xd8a4, 0);
  int offset = *(short *)(editor + 0xda28) - 31;
  if (IsArrangementMode5(editor)) {
    *(short *)(editor + 0xd748) =
        32 + 192 * ((u8)gMusicSong->pattern_count - target_021a2bf4);
    SetControlVisibility(editor + 0xd8a4, 0);
  } else {
    int scroll = SHOWN_TIME / 240;
    *(short *)(editor + 0xd748) =
        offset + ((u8)gMusicSong->pattern_count * 192 + 32 - ((scroll * 192) >> 12));
  }
}
