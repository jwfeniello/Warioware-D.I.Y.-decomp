#include "wwdiy/menu_ui.h"

/* The widget list's virtual slot 9: releases the attached controls. */
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);

/* Releases the event processor's resources: its image, its controls and
 * its heap block. */
extern "C" void ReleaseEventProc(EventProc *proc)

{
  ReleaseImageBuffer(&proc->image);
  ((DispatchSlot9 *)(proc))->method_9();
  if (proc->heap308 == 0) {
    return;
  }
  FreeHeapLocked(proc->heap308);
  proc->heap308 = 0;
  return;
}
