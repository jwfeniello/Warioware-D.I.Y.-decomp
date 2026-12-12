/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseWeightedChord ov018_021faedc_usa_ChooseWeightedChord
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Chord {
  u8 flag, mode;
  s8 notes[5];
};
extern "C" {
extern u8 target_01ffe200[];
unsigned NextMicrogameRandomValue(void *);
}

extern "C" Chord ChooseWeightedChord(u8 *s, int allowed,
                                                        int preferred,
                                                        u8 exclude) {
  int choices[28];
  int count = 0;
  for (int i = 0; i < 7; ++i) {
    if (!(exclude & ((*(Chord **)(s + 0x3560))[i].flag)) &&
        (allowed & ((*(Chord **)(s + 0x3560))[i].flag))) {
      choices[count++] = i;
      if (((*(Chord **)(s + 0x3560))[i].flag) & 17)
        choices[count++] = i;
      if (preferred & ((*(Chord **)(s + 0x3560))[i].flag))
        choices[count++] = i;
    }
  }
  int which = choices[NextMicrogameRandomValue(target_01ffe200) % count];
  return (*(Chord **)(s + 0x3560))[which];
}
