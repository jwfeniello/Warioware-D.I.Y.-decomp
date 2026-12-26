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
extern "C" void DrawMicrogameEditorControls(MicrogameEditor *editor)

{
  ((DispatchSlot8 *)&editor->control)->method_8();
  return;
}

