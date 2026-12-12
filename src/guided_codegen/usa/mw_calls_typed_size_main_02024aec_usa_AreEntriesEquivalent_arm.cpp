/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreEntriesEquivalent main_02024aec_usa_AreEntriesEquivalent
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
int target_02024aec(void *, Entry *, Entry *);
void ResetWorkerEntry(Book *, unsigned),
    MemCopyAsm(void *, void *, unsigned),
    MemFill32_0209561c(void *, int, unsigned);
}

extern "C" int AreEntriesEquivalent(void *context, Entry *a,
                                                      Entry *b) {
  if (!a)
    MemClearWrapper(6222);
  if (!b)
    MemClearWrapper(6223);
  if (target_022457a4(a, b))
    return 1;
  unsigned long long ia = target_0224560c(a), ib = target_0224560c(b);
  if (ia && ia == ib)
    return 1;
  int first = target_02245634(context, a);
  int second = target_02245634(context, b);
  if (first > 0 && second > 0 && first == second)
    return 1;
  return 0;
}
