/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindAvailableSoundNoteRow ov018_021ec028_usa_FindAvailableSoundNoteRow
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
/* NAMES END */
typedef signed char s8;
struct Pattern {
  s8 bytes[276];
};
struct Song {
  s8 header[7];
  Pattern patterns[1];
};
extern "C" {
extern Song *gMusicEditSong;
extern int gMusicEditPatternIndex;
}

extern "C" int FindAvailableSoundNoteRow(void *, int column,
                                                            int value) {
  s8 *pat = (s8 *)gMusicEditSong + 7 + gMusicEditPatternIndex * 276;
  for (int i = 0; i < 4; ++i) {
    int addr = column + (int)pat;
    int entry = ((s8 *)addr + i * 32)[128];
    if (entry == -1 || value == entry)
      return i;
  }
  return -1;
}
