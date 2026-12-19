/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshPatternOverview ov018_021eac94_usa_RefreshPatternOverview_v0
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetSpriteAnimationIndex target_0200aa2c
#define RefreshPatternOverview_data_021fb100 target_021fb100
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
#define ConfigureScoreWindow target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define ShowBarTextThenDefault target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SaveUndoPattern target_021e973c
#define MarkNoteEditorEdited target_021e9834
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreWindow(u8 *), SetMusicSettingSpriteFrame107(u8 *, int), SetMusicSettingSpriteFrame10C(u8 *, int),
    ShowBarTextThenDefault(u8 *, int), SetSoundEditorPanelFlags_021e6f48(u8 *, int), SaveUndoPattern(u8 *),
    MarkNoteEditorEdited(u8 *);
int GetMessageString(u8 *, int);
}
/* A 368-byte control: flags byte at +32, sprite at +200. */
struct Widget {
  u8 bytes[368];
};
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(u8 *, int);
extern const short RefreshPatternOverview_data_021fb100[]; /* first animation per melodic track */
}

#define OVERVIEW_WIDGETS 0x6214

/* Updates the pattern overview: for each of the 8 beats of the edited
 * pattern, sets one sprite per melodic track to a 4-bit mask of which steps
 * of the beat hold a note (bit 3 = first step), and one sprite for the
 * rhythm track where a bit is set if any drum row has a hit at that step. */
extern "C" void RefreshPatternOverview(u8 *editor) {
  signed char *notes;
  for (int beat = 0; beat < 8; ++beat) {
    for (int track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
      int mask = 0;
      notes = gMusicEditSong->patterns[gMusicEditPatternIndex].notes[0];
      for (int bit = 3; bit >= 0; --bit) {
        mask <<= 1;
        if ((notes + beat * 4 + track * MUSIC_STEPS)[bit] != MUSIC_NO_NOTE)
          mask |= 1;
      }
      u8 *w = ((Widget *)(editor + OVERVIEW_WIDGETS))[beat + (track * 8 + 4)].bytes;
      SetSpriteAnimationIndex(w + 200, mask + RefreshPatternOverview_data_021fb100[track]);
      w[32] &= ~16;
    }
    int mask = 0;
    notes = gMusicEditSong->patterns[gMusicEditPatternIndex].notes[0];
    for (int bit = 3; bit >= 0; --bit) {
      mask <<= 1;
      int row;
      int step = beat * 4 + bit;
      signed char *cell = notes + step;
      for (row = 0; row < MUSIC_DRUM_ROWS; ++row)
        if ((cell + row * MUSIC_STEPS)[MUSIC_PATTERN_DRUMS_OFFSET] != MUSIC_NO_NOTE) /* drums[row][step] */
          break;
      if (row != MUSIC_DRUM_ROWS)
        mask |= 1;
    }
    u8 *w = ((Widget *)(editor + OVERVIEW_WIDGETS))[beat + 36].bytes;
    SetSpriteAnimationIndex(w + 200, mask + 126);
    w[32] &= ~16;
  }
}
