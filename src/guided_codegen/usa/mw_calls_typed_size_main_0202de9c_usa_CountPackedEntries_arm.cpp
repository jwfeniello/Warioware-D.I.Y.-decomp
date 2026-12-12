/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountPackedEntries main_0202de9c_usa_CountPackedEntries
#define ReadRuleBits target_0202d690
/* NAMES END */
typedef unsigned char u8;
extern "C" int ReadRuleBits(const u8 *, int, int);

extern "C" int CountPackedEntries(const u8 *data) {
  int i;
  for (i = 0; i < 6; i++) {
    if (!ReadRuleBits(data + i, 0, 4))
      break;
  }
  return i;
}
