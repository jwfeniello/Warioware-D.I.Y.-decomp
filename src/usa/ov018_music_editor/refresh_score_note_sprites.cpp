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
/* A 368-byte control: flags byte at +32, x at +0x14, y at +0x16, sprite at +200. */
struct Widget {
  u8 bytes[368];
};
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(u8 *, int);
void RefreshDrumColumnNotes(u8 *, int);
}

#define SHORT_AT(o) (*(short *)(editor + (o)))
#define FIRST_VISIBLE_STEP (*(int *)(editor + 0x2b74c))
#define NOTE_WIDGETS 0xb08c   /* 128 widgets: one per step and drum row */
#define BEAT_WIDGETS 0x16964  /* 8 widgets, one per beat */

/* The note control at a byte offset. The offset goes in by reference: retail
 * multiplies it out once and adds it to two bases. */
#pragma always_inline on
static inline u8 *GetNoteWidget(u8 *editor, const int &offset) { return editor + NOTE_WIDGETS + offset; }

/* Repositions the score for the edited track. Scrolls the score to the first
 * visible step (12 pixels per step), then for a melodic track places one
 * sprite per step at its note's height, hides sprites of notes outside the
 * visible area and hides the 96 remaining sprites; for the rhythm track it
 * calls RefreshDrumColumnNotes for each step instead. Then shows the beat
 * widgets of the visible beats and the melodic or rhythm panel. */
extern "C" void RefreshScoreNoteSprites(u8 *editor) {
  int scroll;
  SHORT_AT(0xafc8) = 120 - FIRST_VISIBLE_STEP * 12;
  short y = SHORT_AT(0xafca) = 84;
  SHORT_AT(0x174f8) = SHORT_AT(0xafc8);
  SHORT_AT(0x174fa) = y;
  scroll = SHORT_AT(0xafc8) - 120;
  signed char *notes = gMusicEditSong->patterns[gMusicEditPatternIndex].notes[0] + gMusicEditTrack * MUSIC_STEPS;
  if (gMusicEditTrack != 4) {
    for (int step = 0; step <= MUSIC_STEPS - 1; ++step) {
      signed char note;
      int offset = step * (int)sizeof(Widget);
      u8 *w = GetNoteWidget(editor, offset);
      note = notes[step];
      SetSpriteAnimationIndex(w + 200, gMusicEditTrack * 2 + 49);
      *(short *)(editor + offset + NOTE_WIDGETS + 0x16) = (-note) * 6 + 72; /* y */
      SetControlVisibility(w, note != MUSIC_NO_NOTE);
      w[32] |= 16;
      if (scroll + *(short *)(editor + offset + NOTE_WIDGETS + 0x14) < -96) /* x */
        SetControlVisibility(w, 0);
      if (scroll + *(short *)(editor + offset + NOTE_WIDGETS + 0x14) > 96)
        SetControlVisibility(w, 0);
    }
    for (int i = MUSIC_STEPS; i <= 127; ++i) {
      u8 *w = ((Widget *)(editor + NOTE_WIDGETS))[i].bytes;
      SetControlVisibility(w, 0);
      w[32] &= ~16;
    }
  } else
    for (int step = 0; step <= MUSIC_STEPS - 1; ++step)
      RefreshDrumColumnNotes(editor, step);
  for (int beat = 0; beat < 8; ++beat) {
    int inside = 0;
    if (FIRST_VISIBLE_STEP <= beat * 4 && beat * 4 < FIRST_VISIBLE_STEP + 16)
      inside = 1;
    SetControlVisibility(((Widget *)(editor + BEAT_WIDGETS))[beat].bytes, inside);
  }
  SetControlVisibility(editor + 0x1cf5c, gMusicEditTrack != 4);
  SetControlVisibility(editor + 0x1ba64, gMusicEditTrack == 4);
}
