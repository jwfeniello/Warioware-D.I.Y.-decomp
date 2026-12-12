/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyWidgetWaveOffsets main_020121c8_usa_ApplyWidgetWaveOffsets
#define UpdateChildWidgetsWithTime target_0200fef8
#define SetWidgetPosition target_0200e560
#define AdvanceComponentTimeIfActive target_0200df2c
#define InitializeReverseResourceCursor target_0200ffb8
#define InitializeReverseWidgetEnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define GetVectorLastElementPtr target_0200fff4
#define PopVectorBack_02010008 target_02010008
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"
extern "C" void AdvanceComponentTimeIfActive(Collection *, int),
    UpdateChildWidgetsWithTime(Collection *, int), SetWidgetPosition(Item *, int, int);
extern "C" signed char target_020b755c[][2];

extern "C" void ApplyWidgetWaveOffsets(Collection *owner,
                                                         int arg) {
  UpdateChildWidgetsWithTime(owner, arg);
  int step = (*(int *)((char *)owner + 12) / 4096) & 15;
  if (*(int *)((char *)owner + 0xd8) == 1) {
    Iterator it, previous, end;
    InitializeReverseResourceCursor(&it, &owner->list);
    while ((InitializeReverseWidgetEnd(&end, &owner->list), IteratorNotEqual_0200ffa0(&it, &end))) {
      Item *item = *GetVectorLastElementPtr(&it);
      SetWidgetPosition(item, target_020b755c[step][0], target_020b755c[step][1]);
      step = (step + 2) & 15;
      PopVectorBack_02010008(&previous, &it, 0);
    }
  }
}
