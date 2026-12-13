/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08A_021e24c4 ov018_021e24c4_usa_idavirtual
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/music_editor.h"

/* The scene's second base class, whose vtable is NoteEditor.vtable38. */
struct SceneBase38 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
};

/* Calls virtual function 8 of the note editor's base object at 0x38. */
extern "C" void CallMember38Virtual08A_021e24c4(NoteEditor *editor)
{
  ((SceneBase38 *)&editor->vtable38)->method_8();
}
