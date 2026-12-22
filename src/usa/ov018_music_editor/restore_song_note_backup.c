typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_lib_nitro.h"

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
