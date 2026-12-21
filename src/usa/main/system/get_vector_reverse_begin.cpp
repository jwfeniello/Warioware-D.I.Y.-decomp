struct Cursor {
  void **position;
};
/* A std::reverse_iterator: `current` caches base - 1 when dereferenced. */
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct Sequence;
extern "C" void GetVectorEnd(Cursor *, Sequence *);

/* rbegin() of a pointer vector: a reverse iterator whose base is the
 * vector's end. The volatile copy stands for the temporary iterator of the
 * retail code; the plain assignment compiles differently. */
extern "C" void GetVectorReverseBegin(ReverseCursor *self, Sequence *sequence) {
  Cursor end;
  GetVectorEnd(&end, sequence);
  void **value = end.position;
  volatile Cursor temp;
  temp.position = value;
  self->base.position = end.position;
}
