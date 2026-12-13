/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021df020 ov013_021df020_usa_cppvirtual
/* NAMES END */
#include "wwdiy/record_home.h"

/* The scene's control (SceneBase.control), as far as its virtual slot 8. */
struct RecordHomeControl {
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
extern "C" void CallMember38Virtual08_021df020(RecordHome *home)

{
  ((RecordHomeControl *)&home->base.control)->method_8();
  return;
}
