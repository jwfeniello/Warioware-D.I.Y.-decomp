/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySoundPatternThirdValues ov018_021f4df8_usa_ApplySoundPatternThirdValues
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *volatile target_021a2c1c;

extern "C" void ApplySoundPatternThirdValues(u8 *s,
                                                                int offset) {
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    (offset + (target_021a2c1c + i * 276))[0x111] = (s + i)[0x20a00];
  }
}
