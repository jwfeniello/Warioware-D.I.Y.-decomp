/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021decb4 ov027_021decb4_usa_idavirtual
/* NAMES END */
#include "wwdiy/record_dj.h"

/* The scene's control (SceneBase.control) as a class: slot 8 is called
 * here (probably the draw; not looked at). */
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

/* A second source of the same function as the _cppvirtual file: calls
 * virtual slot 8 of the scene's control. */
extern "C" void  CallMember38Virtual08_021decb4(RecordDj *dj)
{
  ((VirtualInterface0 *)&dj->base.control)->invoke();
}
