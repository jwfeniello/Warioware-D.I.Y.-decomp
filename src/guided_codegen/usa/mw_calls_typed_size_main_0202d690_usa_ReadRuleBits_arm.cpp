/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRuleBits main_0202d690_usa_ReadRuleBits
/* NAMES END */
typedef unsigned char u8;

// Reads `width` bits (at most 32) at bit `bit` of a little-endian bit field,
// as the packed rules store them (SavedCondition, SavedAction in
// wwdiy/microgame.h; WriteRuleBits writes them). Returns them zero-extended.
extern "C" int ReadRuleBits(const u8 *data, int bit, int width) {
  if (width > 32)
    width = 32;
  unsigned value = 0;
  int shift = 0;
  int left = width;
  // One byte per pass: the bits from bit % 8 up of byte bit / 8.
  while (left > 0) {
    int index = bit / 8;
    int start = bit % 8;
    int byte = data[index];
    value += (byte >> start) << shift;
    left -= 8 - start;
    shift += 8 - start;
    bit = (bit + 8) & ~7;
  }
  return (value << (32 - width)) >> (32 - width);  // drop bits past the field
}
