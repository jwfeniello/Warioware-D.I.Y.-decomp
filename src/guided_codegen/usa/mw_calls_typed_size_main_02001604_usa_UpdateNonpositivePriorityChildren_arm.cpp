typedef unsigned char u8;
struct Child {
  virtual void slot0();
  virtual void destroy();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void update(int);
  u8 pad[8];
  u8 expired;
  u8 padding[3];
  int priority;
};
struct Cursor {
  Child **current;
};
struct List {
  Child **data;
  int size, capacity;
};
struct Group {
  int *vtable;
  List list;
};
extern "C" {
void target_0200147c(Cursor *, List *),
    target_02001590(Cursor *, List *, Cursor);
}
extern "C" void
main_02001604_usa_UpdateNonpositivePriorityChildren(Group *group) {
  Cursor it, next, end;
  it.current = group->list.data;
  while (it.current != (target_0200147c(&end, &group->list), end.current)) {
    Child *child = *it.current;
    if (!child)
      continue;
    if (child->priority > 0)
      break;
    child->update(*(int *)((u8 *)group + group->vtable[-3] + 28));
    child = *it.current;
    if (child->expired) {
      if (child)
        child->destroy();
      target_02001590(&next, &group->list, it);
      it = next;
    } else
      ++it.current;
  }
}
