/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindOrInsertEntry main_02024bf8_usa_FindOrInsertEntry
#define GetNetworkStatusFlags target_020249b4
#define AreEntriesEquivalent target_02024aec
#define MemClearWrapper target_02020b8c
#define MemCopyAsm target_020956d8
#define ResetWorkerEntry target_02024eac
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

extern "C" int FindOrInsertEntry(Book *s, Entry *entry,
                                                   int *output, int slot,
                                                   unsigned char probe) {
  if (!target_02218f98())
    return 1;
  if (!GetNetworkStatusFlags(entry))
    return 2;
  if (AreEntriesEquivalent(s->context, s->self, entry))
    return 5;
  for (int i = 0; i < s->count; ++i)
    if (AreEntriesEquivalent(s->context, &s->entries[i], entry)) {
      if (output)
        *output = i;
      return 4;
    }
  if (slot >= 0) {
    if (slot >= s->count)
      MemClearWrapper(6306);
    if (slot >= s->count || GetNetworkStatusFlags(&s->entries[slot]))
      slot = -1;
  } else {
    for (int i = 0; i < s->count; ++i)
      if (!GetNetworkStatusFlags(&s->entries[i])) {
        slot = i;
        break;
      }
  }
  if (slot >= 0 && slot < s->count) {
    if (!probe) {
      MemCopyAsm(entry, &s->entries[slot], 12);
      s->changed = 1;
      s->dirty = 1;
    }
    if (output)
      *output = slot;
    return 0;
  }
  return 3;
}
