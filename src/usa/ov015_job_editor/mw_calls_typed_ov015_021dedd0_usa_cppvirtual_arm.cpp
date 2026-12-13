/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021dedd0 ov015_021dedd0_usa_cppvirtual
/* NAMES END */
#include "wwdiy/job_editor.h"

/* The scene's control (SceneBase.control) seen through its vtable. */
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

/* A virtual of the job editor: calls virtual slot 8 of the scene's control
 * (probably its draw). */
extern "C" void CallMember38Virtual08_021dedd0(JobEditor *editor)
{
  ((DispatchSlot8 *)&editor->base.control)->method_8();
}
