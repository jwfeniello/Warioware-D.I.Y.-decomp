/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChildWidgetsWithTime main_0200fef8_usa_UpdateChildWidgetsWithTime
#define AdvanceComponentTimeIfActive target_0200df2c
#define InitializeReverseResourceCursor target_0200ffb8
#define InitializeReverseWidgetEnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define GetVectorLastElementPtr target_0200fff4
#define PopVectorBack_02010008 target_02010008
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"
extern "C" void AdvanceComponentTimeIfActive(Collection *, int);
class Widget {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void update(int);
};

extern "C" void UpdateChildWidgetsWithTime(Collection *owner,
                                                             int arg) {
  AdvanceComponentTimeIfActive(owner, arg);
  if (!owner->flags.visible || !owner->state.active)
    return;
  Iterator it, previous, end;
  InitializeReverseResourceCursor(&it, &owner->list);
  while ((InitializeReverseWidgetEnd(&end, &owner->list), IteratorNotEqual_0200ffa0(&it, &end))) {
    Item *item = *GetVectorLastElementPtr(&it);
    ((Widget *)item)->update(arg);
    PopVectorBack_02010008(&previous, &it, 0);
  }
}
