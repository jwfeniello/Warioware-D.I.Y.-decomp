/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySoundPatternSecondValues ov018_021f4dac_usa_ApplySoundPatternSecondValues
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *volatile target_021a2c1c;

extern "C" void ApplySoundPatternSecondValues(u8 *s,
                                                                 int offset) {
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    (offset + (target_021a2c1c + i * 276))[0x10c] = (s + i)[0x20a30];
  }
}
