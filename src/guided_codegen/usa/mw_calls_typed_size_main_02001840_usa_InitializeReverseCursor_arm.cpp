/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeReverseIterator main_02001840_usa_InitializeReverseCursor
/* NAMES END */
struct Cursor {
  void **position;
};
/* A std::reverse_iterator: `current` caches base - 1 when dereferenced. */
struct ReverseCursor {
  void **current;
  Cursor base;
};

/* Makes a reverse iterator whose base is `cursor`; given a vector (whose
 * first word is its data) it gives rend(). The two volatile copies stand
 * for the temporary iterators of the retail code; the plain form compiles
 * differently. */
extern "C" void MakeReverseIterator(ReverseCursor *self, const Cursor *cursor) {
  volatile Cursor end, temp;
  void **value = cursor->position;
  end.position = value;
  temp.position = value;
  self->base.position = value;
}
