/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshLocalEntry main_02024900_usa_RefreshLocalEntry
#define MemClearWrapper target_02020b8c
#define MemCopyAsm target_020956d8
#define GetNetworkStatusFlags target_020249b4
#define AreEntriesEquivalent target_02024aec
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
  unsigned long long id;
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
extern "C" {
unsigned long long target_02245694(void *);
void target_022456c8(Entry *, unsigned long long),
    target_02245704(void *, Entry *);
}

extern "C" void RefreshLocalEntry(Book *s) {
  if (!s->initialized)
    MemClearWrapper(6009);
  if (!s->context)
    MemClearWrapper(6010);
  if (!s->self)
    MemClearWrapper(6011);
  s->id = target_02245694(s->context);
  if (s->id)
    target_022456c8(s->self, s->id);
  else {
    target_02245704(s->context, s->self);
    MemCopyAsm(s->self, s->backup, 12);
    s->fresh = 1;
  }
  target_02245704(s->context, s->alternate);
}
