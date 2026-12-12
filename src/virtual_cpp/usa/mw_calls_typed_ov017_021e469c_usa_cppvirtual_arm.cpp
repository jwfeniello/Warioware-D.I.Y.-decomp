/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08A_021e469c ov017_021e469c_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

/* The scene's own control at 0x38, seen as a C++ object; only the slot
 * used here matters. */
struct SceneControl {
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

/* Calls virtual method 8 of the scene's control at 0x38. */
extern "C" void CallMember38Virtual08A_021e469c(GraphicsEditor *editor)

{
  ((SceneControl *)&editor->vtable38)->method_8();
  return;
}
