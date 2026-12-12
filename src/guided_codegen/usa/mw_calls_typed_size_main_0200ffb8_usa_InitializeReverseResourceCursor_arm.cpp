/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeReverseResourceCursor main_0200ffb8_usa_InitializeReverseResourceCursor
#define GetVectorElementPtr target_0200ffe0
/* NAMES END */
struct Cursor {
  void **position;
};
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct Sequence;
extern "C" void GetVectorElementPtr(Cursor *, Sequence *);

extern "C" void
InitializeReverseResourceCursor(ReverseCursor *self,
                                                  Sequence *seq) {
  Cursor end;
  GetVectorElementPtr(&end, seq);
  Cursor copy = end;
  self->base.position = copy.position;
}
