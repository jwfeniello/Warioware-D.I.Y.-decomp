struct Cursor {
  void **position;
};
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct Sequence;
extern "C" void target_0200ffe0(Cursor *, Sequence *);

extern "C" void
main_0200ffb8_usa_InitializeReverseResourceCursor(ReverseCursor *self,
                                                  Sequence *seq) {
  Cursor end;
  target_0200ffe0(&end, seq);
  Cursor copy = end;
  self->base.position = copy.position;
}
