/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021df8a0 ov011_021df8a0_usa_cppvirtual
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* The scene's control (SceneBase.control at 0x38), as far as its vtable
 * is used here. */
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

/* Slot 9 of the staff roll's vtable: calls virtual slot 8 of its control
 * (meaning unknown). */
extern "C" void CallMember38Virtual08_021df8a0(StaffRoll *scene)

{
  ((DispatchSlot8 *)&scene->base.control)->method_8();
  return;
}

