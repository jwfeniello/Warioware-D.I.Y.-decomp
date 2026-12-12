/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeReverseEnd main_020017e4_usa_InitializeReverseEnd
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

extern "C" void InitializeReverseEnd(ReverseCursor *self,
                                                       Sequence *sequence) {
  Cursor end;
  GetVectorEnd(&end, sequence);
  void **value = end.position;
  volatile Cursor temp;
  temp.position = value;
  self->base.position = end.position;
}
