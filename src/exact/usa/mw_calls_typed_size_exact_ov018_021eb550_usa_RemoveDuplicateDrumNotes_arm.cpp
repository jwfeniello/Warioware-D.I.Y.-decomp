/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveDuplicateDrumNotes ov018_021eb550_usa_RemoveDuplicateDrumNotes
/* NAMES END */
typedef unsigned char u8;
struct Pattern {
  signed char notes[8][32];
  signed char tail[20];
};
struct Song {
  signed char header[7];
  Pattern patterns[1];
};
extern "C" {
extern Song *target_021a2c50;
extern int target_021a2bac;
}
#define DRUM(r) (*(signed char *)((u8 *)target_021a2c50 + target_021a2bac * 0x114 + step + (r) * 32 + 0x87))

extern "C" void RemoveDuplicateDrumNotes(u8 *s, int step) {
  int row;
  for (row = 3; row >= 1; row--) {
    for (int other = row - 1; other >= 0; other--) {
      Pattern *pat = &target_021a2c50->patterns[target_021a2bac];
      int off = row * 32 + step;
      if ((pat->notes[4] + off)[0] != -1 && (pat->notes[4] + off)[0] == pat->notes[other + 4][step]) {
        pat->notes[row + 4][step] = -1;
        break;
      }
    }
  }
  for (row = 0; row < 3; row++) {
    if (DRUM(row) == -1) {
      for (int i = row; i < 3; i++) {
        Pattern *pat = &target_021a2c50->patterns[target_021a2bac];
        pat->notes[i + 4][step] = pat->notes[i + 5][step];
      }
      DRUM(3) = -1;
    }
  }
}
