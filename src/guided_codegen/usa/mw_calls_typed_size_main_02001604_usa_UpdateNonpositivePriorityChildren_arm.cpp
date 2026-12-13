/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNonpositivePriorityChildren main_02001604_usa_UpdateNonpositivePriorityChildren
#define GetVectorEnd target_0200147c
#define ErasePointerVectorItem target_02001590
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;

/* An object in an update list. */
struct Child {
  virtual void slot0();
  virtual void destroy();          /* slot 1: deleting destructor */
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void update(int frameTime);
  u8 pad4[8];
  u8 expired;                      /* 0x0C set when it is to be removed */
  u8 padD[3];
  int priority;                    /* 0x10 */
};
struct Cursor {
  Child **current;
};
struct ChildList {                 /* a PointerVector of Child */
  Child **data;
  int size, capacity;
};
/* An update list: a class with Task as a virtual base and the list at 4. */
struct Group {
  int *vtable;
  ChildList list;
};
extern "C" {
void GetVectorEnd(Cursor *, ChildList *),
    ErasePointerVectorItem(Cursor *, ChildList *, Cursor);
}

/* Updates the children of the group that have a priority of 0 or less,
 * passing the group's frame time (from its Task, found through the virtual
 * base offset at vtable[-3]); stops at the first child with a positive
 * priority. A child marked expired after its update is deleted and erased
 * from the list. A null entry is not stepped over (the loop would not
 * end). */
extern "C" void UpdateNonpositivePriorityChildren(Group *group) {
  Cursor it, next, end;
  it.current = group->list.data;
  while (it.current != (GetVectorEnd(&end, &group->list), end.current)) {
    Child *child = *it.current;
    if (!child)
      continue;
    if (child->priority > 0)
      break;
    child->update(((Task *)((u8 *)group + group->vtable[-3]))->frameTime);
    child = *it.current;
    if (child->expired) {
      if (child)
        child->destroy();
      ErasePointerVectorItem(&next, &group->list, it);
      it = next;
    } else
      ++it.current;
  }
}
