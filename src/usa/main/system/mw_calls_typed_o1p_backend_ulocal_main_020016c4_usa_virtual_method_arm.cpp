/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComponentAdvanceAndUpdate main_020016c4_usa_virtual_method
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;

/* A class with Task as a virtual base; slots 5-7 are its frame work. */
struct Component {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
};

/* The frame update of a class that inherits Task virtually: unless the
 * task is paused, stores the frame time and adds it to the total, calls
 * slots 6, 5 and 7, and counts the update. The Task is looked up again
 * (TASK_OF) after each step, as the retail code does. */
extern "C" void ComponentAdvanceAndUpdate(Component *component, int frameTime) {
  if (TASK_OF(component)->paused)
    return;
  TASK_OF(component)->frameTime = frameTime;
  Task *task = TASK_OF(component);
  task->time += task->frameTime;
  component->slot6();
  component->slot5();
  component->slot7();
  ++TASK_OF(component)->frames;
}
