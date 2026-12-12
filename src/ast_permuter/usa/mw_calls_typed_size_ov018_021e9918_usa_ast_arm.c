/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BackupSongNoteData ov018_021e9918_usa_ast
#define MemCopyAsm target_020956d8
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;

extern int MemCopyAsm();
extern unsigned int gMusicEditPatternIndex;
extern unsigned int gMusicEditSong;

void BackupSongNoteData(void *a0)
{
  int new_var;
  int i;
  i = 0;
  do
  {
    MemCopyAsm((a0 + 179429) + (i * 32), ((gMusicEditSong + 7) + (gMusicEditPatternIndex * 276)) + (i * 32), 32);
    i += 1;
  }
  while (i < 4);
  new_var = (gMusicEditSong + 7) + (gMusicEditPatternIndex * 276);
  MemCopyAsm(a0 + 179557, new_var + 128, 128);
  return;
}

