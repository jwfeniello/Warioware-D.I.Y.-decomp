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

extern "C" int main_02024bf8_usa_FindOrInsertEntry(Book *s, Entry *entry,
                                                   int *output, int slot,
                                                   unsigned char probe) {
  if (!target_02218f98())
    return 1;
  if (!target_020249b4(entry))
    return 2;
  if (target_02024aec(s->context, s->self, entry))
    return 5;
  for (int i = 0; i < s->count; ++i)
    if (target_02024aec(s->context, &s->entries[i], entry)) {
      if (output)
        *output = i;
      return 4;
    }
  if (slot >= 0) {
    if (slot >= s->count)
      target_02020b8c(6306);
    if (slot >= s->count || target_020249b4(&s->entries[slot]))
      slot = -1;
  } else {
    for (int i = 0; i < s->count; ++i)
      if (!target_020249b4(&s->entries[i])) {
        slot = i;
        break;
      }
  }
  if (slot >= 0 && slot < s->count) {
    if (!probe) {
      target_020956d8(entry, &s->entries[slot], 12);
      s->changed = 1;
      s->dirty = 1;
    }
    if (output)
      *output = slot;
    return 0;
  }
  return 3;
}
