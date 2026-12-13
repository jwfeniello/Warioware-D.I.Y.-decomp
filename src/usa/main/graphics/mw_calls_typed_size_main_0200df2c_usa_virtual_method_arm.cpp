/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickDisplayObject main_0200df2c_usa_virtual_method
/* NAMES END */
#include "wwdiy/display.h"

/* The ANIMATE slot as the code calls it here: with the delta, which
 * DisplayVirtual declares without arguments. */
struct AnimateVirtual {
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
  virtual void slot11();
  virtual void slot12();
  virtual void Animate(int delta);
};

/* CDisplayObject's TICK (vtable slot 4): while running, adds `delta` to
 * the timer and calls ANIMATE with it. */
extern "C" void TickDisplayObject(DisplayObject *object, int delta) {
  if (object->flags.running) {
    object->timer += delta;
    ((AnimateVirtual *)object)->Animate(delta);
  }
}
