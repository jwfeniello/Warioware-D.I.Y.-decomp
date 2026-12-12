/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindAvailableSoundNoteRow ov018_021ec028_usa_FindAvailableSoundNoteRow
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
extern Song *target_021a2c50;
extern int target_021a2bac;
}

extern "C" int FindAvailableSoundNoteRow(void *, int column,
                                                            int value) {
  s8 *pat = (s8 *)target_021a2c50 + 7 + target_021a2bac * 276;
  for (int i = 0; i < 4; ++i) {
    int addr = column + (int)pat;
    int entry = ((s8 *)addr + i * 32)[128];
    if (entry == -1 || value == entry)
      return i;
  }
  return -1;
}
