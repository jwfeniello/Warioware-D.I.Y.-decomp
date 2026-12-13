/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtualUpdateIfActive main_0200185c_usa_virtual_method
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;

/* A class with Task as a virtual base. */
struct Component {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
};

/* Unless the object's Task is hidden, calls its virtual slots 10 and 9
 * (probably its drawing; the scene classes draw in slot 9). */
extern "C" void CallVirtualUpdateIfActive(Component *component) {
  if (TASK_OF(component)->hidden == 0) {
    component->slot10();
    component->slot9();
  }
}
