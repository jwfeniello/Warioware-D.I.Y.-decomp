/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySelectionEntry ov002_021eb97c_usa_CopySelectionEntry
/* NAMES END */
typedef unsigned char u8;
struct Name {
  u8 bytes[25];
};
struct Info {
  u8 bytes[19];
};
struct Entry {
  signed char kind, index;
  unsigned short flags;
  Name name;
  Info info;
};

extern "C" Entry *CopySelectionEntry(Entry *d,
                                                        const Entry *s) {
  d->kind = s->kind;
  d->index = s->index;
  d->flags = s->flags;
  d->name = s->name;
  d->info = s->info;
  return d;
}
