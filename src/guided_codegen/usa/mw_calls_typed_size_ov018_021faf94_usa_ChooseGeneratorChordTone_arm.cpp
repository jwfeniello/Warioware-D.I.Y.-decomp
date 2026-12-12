/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseGeneratorChordTone ov018_021faf94_usa_ChooseGeneratorChordTone
#define NextMicrogameRandomValue target_01ff8024
#define GetScaleDegreeForPitch target_021fadf0
#define GetScaleNotePitch target_021fad88
#define FitPitchToEditorRange target_021facec
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
struct Chord {
  u8 root, mode;
  s8 notes[5];
};
extern "C" {
extern const s8 target_02200504[][7];
extern u8 target_01ffe200[];
unsigned NextMicrogameRandomValue(void *);
int GetScaleDegreeForPitch(u8 *, int);
s8 GetScaleNotePitch(u8 *, int, int), FitPitchToEditorRange(u8 *, int, int, int);
}

extern "C" int ChooseGeneratorChordTone(u8 *s, Chord chord,
                                                           int previous,
                                                           int skip) {
  int range = 4, count = 0, picks[10];
  while (!count) {
    for (int i = 0; i < 5; ++i) {
      int note = chord.notes[i];
      if (note == -1 || (i == 3 && skip))
        continue;
      int pitch = GetScaleNotePitch(s, note, 1);
      u8 degree = (GetScaleDegreeForPitch(s, pitch) - 1) % 7;
      if (target_02200504[s[0x350e]][degree] == -1)
        continue;
      if (!i && previous == -1)
        return chord.notes[0];
      s8 offset = 0;
      if (previous != -1)
        offset = FitPitchToEditorRange(s, previous, pitch, range);
      if (offset != -1) {
        picks[count++] = i;
        if (previous - (pitch + offset))
          picks[count++] = i;
      }
    }
    if (!count) {
      if (range >= 11)
        break;
      range += 2;
    }
  }
  if (!count)
    return chord.notes[0];
  return chord.notes[picks[NextMicrogameRandomValue(target_01ffe200) % count]];
}
