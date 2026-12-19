/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneControls_021def6c ov016_021def6c_usa_cppvirtual
/* NAMES END */
#include "wwdiy/ship_screen.h"

/* The scene's control (SceneBase.control, a widget list) as a C++ object;
 * only its virtual slot 8 is called here. */
struct DispatchSlot8 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual int method_8(...);
};

/* Virtual slot 9 of the ship screen: calls virtual slot 8 of its control, which draws the
 * scene's controls (DrawWidgetChildren). */
extern "C" void DrawSceneControls_021def6c(ShipScreen *ship)

{
  ((DispatchSlot8 *)&ship->base.control)->method_8();
  return;
}
