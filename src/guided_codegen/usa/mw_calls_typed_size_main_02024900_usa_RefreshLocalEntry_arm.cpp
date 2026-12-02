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
extern "C" {
unsigned long long target_02245694(void *);
void target_022456c8(Entry *, unsigned long long),
    target_02245704(void *, Entry *);
}

extern "C" void main_02024900_usa_RefreshLocalEntry(Book *s) {
  if (!s->initialized)
    target_02020b8c(6009);
  if (!s->context)
    target_02020b8c(6010);
  if (!s->self)
    target_02020b8c(6011);
  s->id = target_02245694(s->context);
  if (s->id)
    target_022456c8(s->self, s->id);
  else {
    target_02245704(s->context, s->self);
    target_020956d8(s->self, s->backup, 12);
    s->fresh = 1;
  }
  target_02245704(s->context, s->alternate);
}
