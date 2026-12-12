/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteRuleBits main_0202d610_usa_WriteRuleBits
/* NAMES END */
typedef unsigned char u8;

extern "C" void WriteRuleBits(u8 *data, int bit, int width,
                                                unsigned value) {
  if (width > 32)
    width = 32;
  value = (value << (32 - width)) >> (32 - width);
  while (width > 0) {
    int i = bit / 8;
    int start = bit % 8;
    int byte = data[i];
    int high = start + width;
    int low = 8 - start;
    int upper = (byte >> high) << high;
    int lower = (u8)(byte << low) >> low;
    data[i] = (lower | upper) | (value << start);
    value >>= low;
    width -= low;
    bit = (bit + 8) & ~7;
  }
}
