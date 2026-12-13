/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDiyData ov010_021dea5c_usa_idavirtual
/* NAMES END */
#include "wwdiy/diy_data.h"

/* The scene's control (base.control) seen as a C++ object: only its
 * virtual slot 8 is called here, DrawWidgetChildren in the control's
 * vtable (data_ov010_021e2004). */
struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void invoke();
};

/* Slot 9 of the scene's vtable (data_ov010_021e1fa4): calls the control's
 * DrawWidgetChildren, so it probably draws the screen (the same function
 * as the cppvirtual source). */
extern "C" void  DrawDiyData(DiyData *data)
{
  ((VirtualInterface0 *)&data->base.control)->invoke();
}
