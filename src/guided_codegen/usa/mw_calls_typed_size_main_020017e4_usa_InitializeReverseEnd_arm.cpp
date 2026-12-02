struct Cursor {
  void **position;
};
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct Sequence;
extern "C" void target_0200147c(Cursor *, Sequence *);

extern "C" void main_020017e4_usa_InitializeReverseEnd(ReverseCursor *self,
                                                       Sequence *sequence) {
  Cursor end;
  target_0200147c(&end, sequence);
  void **value = end.position;
  volatile Cursor temp;
  temp.position = value;
  self->base.position = end.position;
}
