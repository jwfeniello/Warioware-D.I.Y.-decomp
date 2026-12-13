/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021dff70 ov002_021dff70_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/shop.h"

/* The scene's control's virtual functions; slot 8 is called here. */
struct ControlVirtuals {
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

/* Vtable slot 9 of the scene: calls virtual slot 8 of its control
 * (SceneBase.control). */
extern "C" void CallMember38Virtual08_021dff70(ShopScene *scene)

{
  ((ControlVirtuals *)&scene->base.control)->method_8();
  return;
}
