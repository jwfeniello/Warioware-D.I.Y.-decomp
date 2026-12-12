/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshScoreNoteSprites ov018_021ea7ec_usa_RefreshScoreNoteSprites
#define SetControlVisibility target_0200ea20
#define gMusicEditTrack target_021a2c48
#define RefreshDrumColumnNotes target_021ea6a8
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int), SetMusicSettingSpriteFrame10C(u8 *, int),
    SetPromptTextImmediate(u8 *, int), SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *),
    PlaySoundEditorOpenCloseSound(u8 *);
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

/* Repositions the score for the edited track. Scrolls the score to the first
 * visible step (12 pixels per step), then for a melodic track places one
 * sprite per step at its note's height, hides sprites of notes outside the
 * visible area and hides the 96 remaining sprites; for the rhythm track it
 * calls RefreshDrumColumnNotes for each step instead. Then shows the beat
 * widgets of the visible beats and the melodic or rhythm panel. */
extern "C" void RefreshScoreNoteSprites(u8 *editor) {
  int scroll;
  SHORT_AT(0xafc8) = 120 - FIRST_VISIBLE_STEP * 12;
  SHORT_AT(0xafca) = 84;
  SHORT_AT(0x174f8) = SHORT_AT(0xafc8);
  SHORT_AT(0x174fa) = 84;
  scroll = SHORT_AT(0xafc8) - 120;
  signed char *notes = gMusicEditSong->patterns[gMusicEditPatternIndex].notes[0] + gMusicEditTrack * MUSIC_STEPS;
  if (gMusicEditTrack != 4) {
    for (int step = 0; step < MUSIC_STEPS; ++step) {
      u8 *w = ((Widget *)(editor + NOTE_WIDGETS))[step].bytes;
      signed char note = notes[step];
      SetSpriteAnimationIndex(w + 200, gMusicEditTrack * 2 + 49);
      *(short *)(editor + step * 368 + NOTE_WIDGETS + 0x16) = (-note) * 6 + 72; /* y */
      SetControlVisibility(w, note != MUSIC_NO_NOTE);
      w[32] |= 16;
      int fieldBase = step * 368;
      if (scroll + *(short *)(editor + fieldBase + NOTE_WIDGETS + 0x14) < -96) /* x */
        SetControlVisibility(w, 0);
      if (scroll + *(short *)(editor + fieldBase + NOTE_WIDGETS + 0x14) > 96)
        SetControlVisibility(w, 0);
    }
    /* `scroll` is reused as the counter here, as the retail code does. */
    for (scroll = MUSIC_STEPS; scroll < 128; ++scroll) {
      u8 *w = ((Widget *)(editor + NOTE_WIDGETS))[scroll].bytes;
      SetControlVisibility(w, 0);
      w[32] &= ~16;
    }
  } else
    for (int step = 0; step < MUSIC_STEPS; ++step)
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
