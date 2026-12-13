/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindAvailableSoundNoteRow ov018_021ec028_usa_FindAvailableSoundNoteRow
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
/* NAMES END */
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
}

/* Returns the first rhythm row at `step` of the pattern being edited that is
 * empty or already holds `drum`, or -1 when all four rows hold other drums. */
extern "C" int FindAvailableSoundNoteRow(NoteEditor *editor, int step,
                                                            int drum) {
  signed char *pattern = (signed char *)&gMusicEditSong->patterns[gMusicEditPatternIndex];
  for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
    /* pattern->drums[row][step]. The integer address sum is needed to match
     * the retail code; pointer forms compile differently. */
    int addr = step + (int)pattern;
    int entry = ((signed char *)addr + row * MUSIC_STEPS)[MUSIC_PATTERN_DRUMS_OFFSET];
    if (entry == MUSIC_NO_NOTE || drum == entry)
      return row;
  }
  return -1;
}
