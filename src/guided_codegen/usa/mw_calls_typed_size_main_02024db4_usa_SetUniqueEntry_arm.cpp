/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUniqueEntry main_02024db4_usa_SetUniqueEntry
#define AreEntriesEquivalent target_02024aec
#define MemClearWrapper target_02020b8c
#define GetNetworkStatusFlags target_020249b4
#define ResetWorkerEntry target_02024eac
#define MemCopyAsm target_020956d8
#define MemFill32_0209561c target_0209561c
/* NAMES END */
struct Entry {
  unsigned data[3];
};
struct Book {
  unsigned char initialized, pad, changed, dirty;
  char unknown[116];
  void *context;
  Entry *entries;
  unsigned *map;
  int gap[2];
  int count;
  Entry *self;
  Entry *alternate;
  Entry *backup;
  unsigned idLow, idHigh;
  unsigned char fresh;
};
extern "C" {
void MemClearWrapper(int);
int target_022457a4(Entry *, Entry *);
unsigned long long target_0224560c(Entry *);
int target_02245634(void *, Entry *);
int target_02218f98();
int GetNetworkStatusFlags(Entry *);
int AreEntriesEquivalent(void *, Entry *, Entry *);
void ResetWorkerEntry(Book *, unsigned),
    MemCopyAsm(void *, void *, unsigned),
    MemFill32_0209561c(void *, int, unsigned);
}

extern "C" int SetUniqueEntry(Book *s, Entry *entry,
                                                int index) {
  if (index < 0 || index >= s->count)
    MemClearWrapper(6368);
  if (!target_02218f98())
    return 1;
  if (!GetNetworkStatusFlags(entry))
    return 2;
  if (AreEntriesEquivalent(s->context, s->self, entry))
    return 5;
  for (unsigned i = 0; i < (unsigned)s->count; ++i)
    if (i != (unsigned)index &&
        AreEntriesEquivalent(s->context, &s->entries[i], entry))
      ResetWorkerEntry(s, i);
  if (index >= 0 && index < s->count) {
    MemCopyAsm(entry, &s->entries[index], 12);
    s->changed = 1;
    s->dirty = 1;
    return 0;
  }
  return 2;
}
