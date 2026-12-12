/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshDrumColumnNotes ov018_021ea6a8_usa_RefreshDrumColumnNotes
#define SetControlVisibility target_0200ea20
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(MusicWidget *, int);
}

#define DRUM_ANIMATION 83  /* animation of drum 0; drum d is 83 + d */
#define SCORE_HALF_WIDTH 96

/* Updates the four drum note sprites of `step` in the rhythm view
 * (noteSprites[step + row * 32]): each shows drum id + 83 at
 * y = 72 - 11 * id and is visible when the row holds a drum and lies
 * within 96 px of the grid's centre (the note sprite list's x - 120). At
 * drawStep, rows 1-3 that repeat row 0's drum are hidden. */
extern "C" void RefreshDrumColumnNotes(NoteEditor *editor, int step) {
  int scroll = editor->noteSpriteList.x - 120;
  for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
    int slot = step + (row << 5);
    /* drums[row][step]; the operand order matches the retail code. */
    int note =
        (step + (signed char *)&gMusicEditSong->patterns[gMusicEditPatternIndex] +
         (row << 5))[MUSIC_PATTERN_DRUMS_OFFSET];
    MusicWidget *w = &editor->noteSprites[slot];
    SetSpriteAnimationIndex(w->image, note + DRUM_ANIMATION);
    w->y = (-note) * DRUM_SLOT_HEIGHT + 72;
    SetControlVisibility(w, note != MUSIC_NO_NOTE);
    w->flags |= 16;
    if (scroll + w->x < -SCORE_HALF_WIDTH)
      SetControlVisibility(w, 0);
    if (scroll + w->x > SCORE_HALF_WIDTH)
      SetControlVisibility(w, 0);
    int sel = editor->drawStep;
    if (sel == step && row != 0) {
      /* drums[0][sel], computed as an integer address as in the retail code. */
      long pos = (long)gMusicEditSong + gMusicEditPatternIndex * (long)sizeof(MusicPattern);
      pos += sel;
      if (note == ((signed char *)pos)[MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET])
        SetControlVisibility(w, 0);
    }
  }
}
