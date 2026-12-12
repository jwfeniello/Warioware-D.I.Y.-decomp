/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransposeGeneratedNotes ov018_021fa330_usa_TransposeGeneratedNotes
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;

extern "C" void TransposeGeneratedNotes(u8 *s, s8 *notes,
                                                           int amount, int low,
                                                           int high) {
  int min = 24, max = 0;
  for (int bar = 0; bar < s[0x350f]; ++bar) {
    for (int i = 0; i < 8; ++i) {
      int slot = i + bar * 8;
      s8 note = notes[slot];
      if (note != -1) {
        note = (s8)(amount + note);
        while (note < low)
          note += 12;
        if (note < min)
          min = note;
        if (note > max)
          max = note;
        notes[slot] = note;
      }
    }
  }
  if (low == 0 && high == 24)
    return;
  if (min >= 14) {
    for (int bar = 0; bar < s[0x350f]; ++bar) {
      for (int i = 0; i < 8; ++i) {
        int slot = i + bar * 8;
        s8 note = notes[slot];
        if (note != -1)
          notes[slot] = note - 12;
      }
    }
    return;
  }
  for (int bar = 0; bar < s[0x350f]; ++bar) {
    for (int i = 0; i < 8; ++i) {
      int slot = i + bar * 8;
      s8 note = notes[slot];
      if (note != -1) {
        while (note < low)
          note += 12;
        while (note > high)
          note -= 12;
        notes[slot] = note;
      }
    }
  }
}
