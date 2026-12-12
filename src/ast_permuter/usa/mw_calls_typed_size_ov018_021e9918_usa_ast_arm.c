/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSongNoteBackup ov018_021e9918_usa_ast
#define MemCopyAsm target_020956d8
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music.h"

typedef _Bool bool;

extern int MemCopyAsm();
extern unsigned int gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;

/* Copies the notes and drum hits of the pattern copy the editor keeps at
 * 0x2BCE5 (the last of four MusicPattern copies at 0x2B9A9; written by
 * CopySceneTrackRowToSave) back into the pattern being edited. MemCopyAsm
 * takes (source, destination, size).
 * 0x2BD65 is the copy's drums (0x2BCE5 + MUSIC_PATTERN_DRUMS_OFFSET). */
void RestoreSongNoteBackup(u8 *editor)
{
  int track;
  MusicPattern *pattern;
  track = 0;
  do
  {
    MemCopyAsm(editor + 0x2BCE5 + track * MUSIC_STEPS,
               gMusicEditSong->patterns[gMusicEditPatternIndex].notes[track], MUSIC_STEPS);
    track += 1;
  }
  while (track < MUSIC_MELODIC_TRACKS);
  pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
  MemCopyAsm(editor + 0x2BD65, pattern->drums, sizeof(pattern->drums));
}
