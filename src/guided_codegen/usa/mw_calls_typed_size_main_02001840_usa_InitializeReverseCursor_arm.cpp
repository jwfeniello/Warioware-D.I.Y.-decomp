/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeReverseCursor main_02001840_usa_InitializeReverseCursor
#define GetVectorEnd target_0200147c
/* NAMES END */
struct Cursor {
  void **position;
};
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct Sequence;
extern "C" void GetVectorEnd(Cursor *, Sequence *);

extern "C" void
InitializeReverseCursor(ReverseCursor *self,
                                          const Cursor *cursor) {
  volatile Cursor end, temp;
  void **value = cursor->position;
  end.position = value;
  temp.position = value;
  self->base.position = value;
}
