typedef unsigned char u8;
extern "C" u8 *volatile target_021a2c1c;

extern "C" void ov018_021f4dac_usa_ApplySoundPatternSecondValues(u8 *s,
                                                                 int offset) {
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    (offset + (target_021a2c1c + i * 276))[0x10c] = (s + i)[0x20a30];
  }
}
