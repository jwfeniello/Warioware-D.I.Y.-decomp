/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021df23c ov020_021df23c_usa_cppvirtual
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The scene's control (the base class at +0x38); slot 8 is
 * DrawWidgetChildren in ov020's vtable. */
struct SceneControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void slot8();
};

/* Scene vtable slot 9: calls slot 8 of the control. */
extern "C" void CallMember38Virtual08_021df23c(MicrogamePlay *play)
{
  ((SceneControl *)play->control)->slot8();
}
