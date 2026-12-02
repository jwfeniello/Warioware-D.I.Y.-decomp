struct Cursor {
  void **position;
};
struct ReverseCursor {
  void **current;
  Cursor base;
};
struct WidgetList {
  void **begin;
};
extern "C" void
main_02010028_usa_InitializeReverseWidgetEnd(ReverseCursor *self,
                                             WidgetList *list) {
  void **value = list->begin;
  Cursor end;
  end.position = value;
  Cursor copy = end;
  self->base.position = copy.position;
}
