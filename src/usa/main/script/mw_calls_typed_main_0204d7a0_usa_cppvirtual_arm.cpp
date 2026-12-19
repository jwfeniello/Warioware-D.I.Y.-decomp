/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEventScene main_0204d7a0_usa_cppvirtual
/* NAMES END */
#include "wwdiy/event_script.h"

/* The control's virtual methods up to slot 8, which draws it. */
struct ControlMethods {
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

/* Virtual slot 9 of the tutorial stage, probably the drawing: passed on to
 * the scene's control. */
extern "C" void DrawEventScene(EventScene *scene)
{
    ((ControlMethods *)&scene->base.control)->draw();
    return;
}
