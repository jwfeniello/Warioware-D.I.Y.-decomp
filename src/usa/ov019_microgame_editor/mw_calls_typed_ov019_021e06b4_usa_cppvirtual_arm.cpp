/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021e06b4 ov019_021e06b4_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The vtable of the scene's own control (MicrogameEditor.control). */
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

/* Calls virtual slot 8 of the scene's own control. */
extern "C" void CallMember38Virtual08_021e06b4(MicrogameEditor *editor)

{
  ((DispatchSlot8 *)&editor->control)->method_8();
  return;
}

