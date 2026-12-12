/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillSoundPercussionRows ov018_021fa018_usa_FillSoundPercussionRows
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Voice {
  u8 count;
  s8 note;
  u8 mask;
};
struct Kit {
  Voice voices[4];
};

extern "C" void FillSoundPercussionRows(u8 *s, s8 *out) {
  for (int i = 0; i < 4; i++) {
    Voice v = (*(Kit **)(s + 0x356c))[(s8)s[0x3519]].voices[i];
    for (int k = 0; k < 4; k++) {
      s8 *line = out + 128 + i * 32 + k * 8;
      int used = 0;
      for (int j = 0; j < 8; j++) {
        if (((v.mask >> (7 - j)) & 1) && used < v.count) {
          line[j] = v.note;
          used++;
        } else
          line[j] = -1;
      }
    }
  }
}
