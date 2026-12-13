/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadSignedRuleBits main_0202d6f8_usa_ReadSignedRuleBits
/* NAMES END */
typedef unsigned char u8;

// As ReadRuleBits, but sign-extends the field: the packed rules store
// positions and time steps as signed fields (e.g. START_X_BIT in
// wwdiy/microgame.h).
extern "C" int ReadSignedRuleBits(const u8 *data, int bit, int width) {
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
  return (int)(value << (32 - width)) >> (32 - width);  // sign-extend the top bit
}
