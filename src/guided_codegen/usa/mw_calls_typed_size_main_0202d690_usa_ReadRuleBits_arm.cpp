/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRuleBits main_0202d690_usa_ReadRuleBits
/* NAMES END */
typedef unsigned char u8;

extern "C" int ReadRuleBits(const u8 *data, int bit,
                                              int width) {
  if (width > 32)
    width = 32;
  unsigned value = 0;
  int shift = 0;
  int left = width;
  while (left > 0) {
    int index = bit / 8;
    int start = bit % 8;
    int byte = data[index];
    value += (byte >> start) << shift;
    left -= 8 - start;
    shift += 8 - start;
    bit = (bit + 8) & ~7;
  }
  return (value << (32 - width)) >> (32 - width);
}
