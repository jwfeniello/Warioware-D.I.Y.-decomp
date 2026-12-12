/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshDrumColumnNotes ov018_021ea6a8_usa_RefreshDrumColumnNotes
#define SetControlVisibility target_0200ea20
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
/* One 0x170-byte drum note sprite control per drums[row][step] entry, from
 * editor +0xb08c. */
struct W {
  u8 bytes[368];
};
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(u8 *, int);
}

/* Updates the four drum note sprites of `step` in the rhythm view: each
 * shows drum id + 83 at y = 72 - 11 * id and is visible when the row holds
 * a drum and lies within 96 px of the scroll centre (editor +0xafc8 - 120).
 * At the step in editor +0x2b754, rows 1-3 that repeat row 0's drum are
 * hidden. */
extern "C" void RefreshDrumColumnNotes(u8 *editor, int step) {
  int scroll = *(short *)(editor + 0xafc8) - 120;
  for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
    int slot = step + (row << 5);
    /* drums[row][step]; the operand order matches the retail code. */
    int note =
        (step + (signed char *)&gMusicEditSong->patterns[gMusicEditPatternIndex] +
         (row << 5))[MUSIC_PATTERN_DRUMS_OFFSET];
    u8 *w = ((W *)(editor + 0xb08c))[slot].bytes;
    SetSpriteAnimationIndex(w + 200, note + 83);
    *(short *)(w + 22) = (-note) * 11 + 72;
    SetControlVisibility(w, note != MUSIC_NO_NOTE);
    w[32] |= 16;
    if (scroll + *(short *)(w + 20) < -96)
      SetControlVisibility(w, 0);
    if (scroll + *(short *)(w + 20) > 96)
      SetControlVisibility(w, 0);
    int sel = *(int *)(editor + 0x2b754);
    if (sel == step && row != 0) {
      /* drums[0][sel], computed as an integer address as in the retail code. */
      long pos = (long)gMusicEditSong + gMusicEditPatternIndex * (long)sizeof(MusicPattern);
      pos += sel;
      if (note == ((signed char *)pos)[MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET])
        SetControlVisibility(w, 0);
    }
  }
}
