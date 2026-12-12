/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteRuleBits main_0202d610_usa_WriteRuleBits
/* NAMES END */
typedef unsigned char u8;

// Stores the low `width` bits (at most 32) of `value` at bit `bit` of a
// little-endian bit field, as the packed rules use (SavedCondition,
// SavedAction in wwdiy/microgame.h; ReadRuleBits reads them back). Bits
// around the field are kept.
extern "C" void WriteRuleBits(u8 *data, int bit, int width, unsigned value) {
  if (width > 32)
    width = 32;
  value = (value << (32 - width)) >> (32 - width);  // keep the low `width` bits
  // One byte per pass: the part of the field in byte bit / 8.
  while (width > 0) {
    int i = bit / 8;
    int start = bit % 8;
    int byte = data[i];
    int high = start + width;
    int low = 8 - start;
    int upper = (byte >> high) << high;           // bits above the field
    int lower = (u8)(byte << low) >> low;         // bits below it
    data[i] = (lower | upper) | (value << start);
    value >>= low;
    width -= low;
    bit = (bit + 8) & ~7;
  }
}
