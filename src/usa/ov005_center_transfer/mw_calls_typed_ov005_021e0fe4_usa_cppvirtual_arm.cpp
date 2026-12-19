/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenterScene ov005_021e0fe4_usa_cppvirtual
/* NAMES END */
#include "wwdiy/center.h"
/* The control's virtual functions; number 8 draws it, probably. */
struct Control {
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

/* CCenter's virtual slot 9: draws the scene's control with everything
 * attached to it. */
extern "C" void DrawCenterScene(CenterScene *scene)
{
  ((Control *)&scene->base.control)->draw();
  return;
}
