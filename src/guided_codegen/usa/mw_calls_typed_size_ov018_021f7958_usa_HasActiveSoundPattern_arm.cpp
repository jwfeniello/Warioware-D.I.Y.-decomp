/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasActiveSoundPattern ov018_021f7958_usa_HasActiveSoundPattern
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *volatile target_021a2c1c;
int IsSoundPatternInactive_021ed3c8(u8 *, int);
}

extern "C" int HasActiveSoundPattern() {
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    if (!IsSoundPatternInactive_021ed3c8(target_021a2c1c, i))
      return 1;
  }
  return 0;
}
