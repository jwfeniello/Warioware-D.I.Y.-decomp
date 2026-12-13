/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRankEntry ov002_021eb97c_usa_CopySelectionEntry
/* NAMES END */
typedef unsigned char u8;

/* ShopRankEntry (wwdiy/shop.h) with its two text blocks as structs, so
 * they are copied whole as the matched code does. */
struct Name {
  u8 bytes[25];
};
struct Info {
  u8 bytes[19];
};
struct Entry {
  signed char group, index;
  unsigned short value;
  Name name;
  Info info;
};

/* Copies rank entry `source` to `dest` field by field and returns `dest`. */
extern "C" Entry *CopyRankEntry(Entry *dest, const Entry *source) {
  dest->group = source->group;
  dest->index = source->index;
  dest->value = source->value;
  dest->name = source->name;
  dest->info = source->info;
  return dest;
}
