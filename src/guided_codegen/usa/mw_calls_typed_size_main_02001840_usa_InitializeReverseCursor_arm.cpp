struct Cursor {
  void **position;
};
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct Sequence;
extern "C" void target_0200147c(Cursor *, Sequence *);

extern "C" void
main_02001840_usa_InitializeReverseCursor(ReverseCursor *self,
                                          const Cursor *cursor) {
  volatile Cursor end, temp;
  void **value = cursor->position;
  end.position = value;
  temp.position = value;
  self->base.position = value;
}
