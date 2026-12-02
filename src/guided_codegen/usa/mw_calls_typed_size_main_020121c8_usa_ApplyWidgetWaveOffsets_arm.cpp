#include "src/guided_codegen/usa/widget_children.h"
extern "C" void target_0200df2c(Collection *, int),
    target_0200fef8(Collection *, int), target_0200e560(Item *, int, int);
extern "C" signed char target_020b755c[][2];

extern "C" void main_020121c8_usa_ApplyWidgetWaveOffsets(Collection *owner,
                                                         int arg) {
  target_0200fef8(owner, arg);
  int step = (*(int *)((char *)owner + 12) / 4096) & 15;
  if (*(int *)((char *)owner + 0xd8) == 1) {
    Iterator it, previous, end;
    target_0200ffb8(&it, &owner->list);
    while ((target_02010028(&end, &owner->list), target_0200ffa0(&it, &end))) {
      Item *item = *target_0200fff4(&it);
      target_0200e560(item, target_020b755c[step][0], target_020b755c[step][1]);
      step = (step + 2) & 15;
      target_02010008(&previous, &it, 0);
    }
  }
}
