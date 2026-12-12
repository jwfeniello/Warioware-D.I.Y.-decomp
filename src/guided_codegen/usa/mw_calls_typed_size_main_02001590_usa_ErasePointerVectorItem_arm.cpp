/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ErasePointerVectorItem main_02001590_usa_ErasePointerVectorItem
#define MemClear target_020b68d0
#define MemMove target_020a8c64
/* NAMES END */
struct Iter {
  void **position;
};
struct Vector {
  void **data;
  int size;
};
extern "C" {
void MemClear(void *, unsigned);
void *MemMove(void *, const void *, unsigned);
}

extern "C" void ErasePointerVectorItem(Iter *out, Vector *v,
                                                         Iter iter) {
  void **p = (*(volatile Iter *)&iter).position;
  char scratch;
  MemClear(&scratch, 1);
  int n = (int)((char *)(v->data + v->size) - (char *)p) / 4 - 1;
  MemMove(p, p + 1, n * 4);
  --v->size;
  out->position = p;
}
