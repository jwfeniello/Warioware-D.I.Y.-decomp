/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021e3f14 ov004_021e3f14_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/company.h"

/* The control's virtual methods; slot 8 is called here (meaning unknown,
 * probably drawing). */
struct ControlMethods {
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

/* Calls virtual slot 8 of the scene's control (scene + 0x38); probably a
 * scene method that forwards to it. */
extern "C" void CallMember38Virtual08_021e3f14(CompanyScene *scene)

{
  ((ControlMethods *)(&scene->base.control))->method_8();
  return;
}
