/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSongNoteBackup ov018_021e9918_usa_ast
#define MI_CpuCopy8 target_020956d8
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern int MI_CpuCopy8();
extern unsigned int gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;

/* Copies the notes and drum hits of backups[3] (saved by
 * CopySceneTrackRowToSave) back into the pattern being edited, track by
 * track and then the drum rows. MI_CpuCopy8 takes (source, destination,
 * size). */
void RestoreSongNoteBackup(NoteEditor *editor)
{
  int track;
  MusicPattern *pattern;
  track = 0;
  do
  {
    MI_CpuCopy8(editor->backups[3].notes[track],
               gMusicEditSong->patterns[gMusicEditPatternIndex].notes[track], MUSIC_STEPS);
    track += 1;
  }
  while (track < MUSIC_MELODIC_TRACKS);
  pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
  MI_CpuCopy8(editor->backups[3].drums, pattern->drums, sizeof(pattern->drums));
}
