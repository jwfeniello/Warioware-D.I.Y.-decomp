struct Iter {
  void **position;
};
struct Vector {
  void **data;
  int size;
};
extern "C" {
void target_020b68d0(void *, unsigned);
void *target_020a8c64(void *, const void *, unsigned);
}

extern "C" void main_02001590_usa_ErasePointerVectorItem(Iter *out, Vector *v,
                                                         Iter iter) {
  void **p = (*(volatile Iter *)&iter).position;
  char scratch;
  target_020b68d0(&scratch, 1);
  int n = (int)((char *)(v->data + v->size) - (char *)p) / 4 - 1;
  target_020a8c64(p, p + 1, n * 4);
  --v->size;
  out->position = p;
}
