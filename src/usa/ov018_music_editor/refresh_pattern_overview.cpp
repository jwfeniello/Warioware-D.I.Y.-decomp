typedef unsigned char u8;
#include "wwdiy/music_access.h"
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
void SetSpriteAnimationIndex(u8 *, short);
/* The first of the 16 mark animations of each melodic track. */
extern const short RefreshPatternOverview_data_021fb100[];
}
#define BEATS 8
#define STEPS_PER_BEAT 4
/* overview: the marks of a melodic track's eight beats, then those of
 * the rhythm. */
#define TRACK_MARK(track, beat) ((beat) + ((track) * BEATS + 4))
#define DRUM_MARK(beat) ((beat) + 36)
#define DRUM_MARK_ANIMATION 126

static inline PatternAccess *EditedPattern() { return (PatternAccess *)&gMusicEditSong->patterns[gMusicEditPatternIndex]; }

/* Updates the pattern overview: for each of the 8 beats of the edited
 * pattern, sets one sprite per melodic track to a 4-bit mask of which steps
 * of the beat hold a note (bit 0 = first step), and one sprite for the
 * rhythm track where a bit is set if any drum row has a hit at that step. */
extern "C" void RefreshPatternOverview(NoteEditor *editor) {
  /* `long` for the registers: int swaps track and mark. */
  for (long beat = 0; beat < BEATS; ++beat) {
    for (long track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
      int mask = 0;
      for (int i = STEPS_PER_BEAT - 1; i >= 0; --i) {
        mask <<= 1;
        if (EditedPattern()->Note(track, beat * STEPS_PER_BEAT + i) != MUSIC_NO_NOTE)
          mask |= 1;
      }
      MusicWidget *mark = &editor->overview[TRACK_MARK(track, beat)];
      SetSpriteAnimationIndex(mark->image, mask + RefreshPatternOverview_data_021fb100[track]);
      mark->flags &= ~16;
    }
    int mask = 0;
    for (int i = STEPS_PER_BEAT - 1; i >= 0; --i) {
      mask <<= 1;
      int step = beat * STEPS_PER_BEAT + i;
      int row;
      for (row = 0; row < MUSIC_DRUM_ROWS; ++row)
        if (EditedPattern()->Drum(row, step) != MUSIC_NO_NOTE)
          break;
      if (row != MUSIC_DRUM_ROWS)
        mask |= 1;
    }
    MusicWidget *mark = &editor->overview[DRUM_MARK(beat)];
    SetSpriteAnimationIndex(mark->image, mask + DRUM_MARK_ANIMATION);
    mark->flags &= ~16;
  }
}
