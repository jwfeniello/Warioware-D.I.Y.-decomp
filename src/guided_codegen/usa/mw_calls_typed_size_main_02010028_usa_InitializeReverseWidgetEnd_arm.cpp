/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeReverseWidgetEnd main_02010028_usa_InitializeReverseWidgetEnd
/* NAMES END */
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
InitializeReverseWidgetEnd(ReverseCursor *self,
                                             WidgetList *list) {
  void **value = list->begin;
  Cursor end;
  end.position = value;
  Cursor copy = end;
  self->base.position = copy.position;
}
