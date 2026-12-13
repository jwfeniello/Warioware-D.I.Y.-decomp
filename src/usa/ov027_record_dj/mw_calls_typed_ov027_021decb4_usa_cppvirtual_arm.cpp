/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021decb4 ov027_021decb4_usa_cppvirtual
/* NAMES END */
#include "wwdiy/record_dj.h"

/* The scene's control (SceneBase.control) as a class: slot 8 is called
 * here (probably the draw; not looked at). */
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

/* A virtual method of the scene: calls virtual slot 8 of its control,
 * which runs it on the controls attached to it. */
extern "C" void CallMember38Virtual08_021decb4(RecordDj *dj)

{
  ((DispatchSlot8 *)&dj->base.control)->method_8();
  return;
}
