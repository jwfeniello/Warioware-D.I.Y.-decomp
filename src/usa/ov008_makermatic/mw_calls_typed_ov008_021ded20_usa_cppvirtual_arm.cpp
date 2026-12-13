/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021ded20 ov008_021ded20_usa_cppvirtual
/* NAMES END */
#include "wwdiy/makermatic.h"

/* The scene's control (SceneBase.control); slot 8 of its vtable. */
struct MakerMaticControl {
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

/* Calls virtual slot 8 of the scene's control (meaning unknown). */
extern "C" void CallMember38Virtual08_021ded20(MakerMatic *scene)
{
  ((MakerMaticControl *)&scene->base.control)->method_8();
  return;
}
