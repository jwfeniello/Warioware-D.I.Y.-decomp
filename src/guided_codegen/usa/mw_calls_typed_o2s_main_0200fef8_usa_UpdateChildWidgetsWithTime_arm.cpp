#include "src/guided_codegen/usa/widget_children.h"
extern "C" void target_0200df2c(Collection *, int);
class Widget {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void update(int);
};

extern "C" void main_0200fef8_usa_UpdateChildWidgetsWithTime(Collection *owner,
                                                             int arg) {
  target_0200df2c(owner, arg);
  if (!owner->flags.visible || !owner->state.active)
    return;
  Iterator it, previous, end;
  target_0200ffb8(&it, &owner->list);
  while ((target_02010028(&end, &owner->list), target_0200ffa0(&it, &end))) {
    Item *item = *target_0200fff4(&it);
    ((Widget *)item)->update(arg);
    target_02010008(&previous, &it, 0);
  }
}
