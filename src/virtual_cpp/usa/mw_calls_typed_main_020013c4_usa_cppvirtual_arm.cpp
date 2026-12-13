/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTask main_020013c4_usa_cppvirtual
/* NAMES END */
#include "wwdiy/system.h"

/* The Task's virtual functions up to the one called here. */
struct TaskMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual int step(...);         /* slot 4: the task's own frame work */
};

/* The frame update of a Task: unless it is paused, stores the frame's time,
 * runs the task's step (slot 4), and adds the time to its total and one
 * to its update count. */
extern "C" void UpdateTask(Task *task, int frameTime)
{
  if (task->paused == 0) {
    task->frameTime = frameTime;
    ((TaskMethods *)task)->step();
    task->time = task->time + task->frameTime;
    task->frames = task->frames + 1;
    return;
  }
  return;
}
