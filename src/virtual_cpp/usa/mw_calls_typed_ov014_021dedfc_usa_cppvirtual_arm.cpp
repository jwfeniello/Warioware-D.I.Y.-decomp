/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021dedfc ov014_021dedfc_usa_cppvirtual
/* NAMES END */
#include "wwdiy/comic_home.h"

/* The scene's control (SceneBase.control) seen through its vtable: slot 8
 * is DrawWidgetChildren (0x02010de4) in its vtable data_ov014_021e31d0. */
struct ControlTable {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual int draw(...);
};

/* Virtual slot 9 of the scene: draws the scene's control and the controls
 * attached to it. */
extern "C" void CallMember38Virtual08_021dedfc(ComicHome *home)
{
  ((ControlTable *)&home->base.control)->draw();
  return;
}
