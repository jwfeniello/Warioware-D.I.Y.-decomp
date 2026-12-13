/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ErasePointerVectorItem main_02001590_usa_ErasePointerVectorItem
#define MemClear target_020b68d0
#define MemMove target_020a8c64
/* NAMES END */
struct Iter {
  void **position;
};
struct Vector {                    /* PointerVector (wwdiy/system.h) */
  void **data;
  int size;
};
extern "C" {
void MemClear(void *, unsigned);
void *MemMove(void *, const void *, unsigned);
}

/* std::vector<T *>::erase(position): moves the elements after `position`
 * down by one, shrinks the vector and returns the position (now the next
 * element) in `out`. The iterator is read through a volatile copy and a
 * one-byte local is cleared as the retail code does (probably an inlined
 * helper object of the library); the plain forms compile differently. */
extern "C" void ErasePointerVectorItem(Iter *out, Vector *vector,
                                       Iter position) {
  void **erased = (*(volatile Iter *)&position).position;
  char scratch;
  MemClear(&scratch, 1);
  int after = (int)((char *)(vector->data + vector->size) - (char *)erased) / 4 - 1;
  MemMove(erased, erased + 1, after * 4);
  --vector->size;
  out->position = erased;
}
