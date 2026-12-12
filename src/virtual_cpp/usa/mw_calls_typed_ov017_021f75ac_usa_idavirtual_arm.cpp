/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08B_021f75ac ov017_021f75ac_usa_idavirtual
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The vtable of the scene's control at 0x38; only slot 8 is called here. */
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

/* Calls virtual slot 8 of the object screen's own control (at 0x38). */
extern "C" void CallMember38Virtual08B_021f75ac(GraphicsObjectMenu *menu)
{
  ((VirtualInterface0 *)&menu->vtable38)->invoke();
}
