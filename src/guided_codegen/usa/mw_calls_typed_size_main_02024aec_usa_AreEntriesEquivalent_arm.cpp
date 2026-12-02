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
void target_02020b8c(int);
int target_022457a4(Entry *, Entry *);
unsigned long long target_0224560c(Entry *);
int target_02245634(void *, Entry *);
int target_02218f98();
int target_020249b4(Entry *);
int target_02024aec(void *, Entry *, Entry *);
void target_02024eac(Book *, unsigned),
    target_020956d8(void *, void *, unsigned),
    target_0209561c(void *, int, unsigned);
}

extern "C" int main_02024aec_usa_AreEntriesEquivalent(void *context, Entry *a,
                                                      Entry *b) {
  if (!a)
    target_02020b8c(6222);
  if (!b)
    target_02020b8c(6223);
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
