typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* The widget list object at 0x38 (vtable38); only slot 8 is called. */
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

/* Calls virtual slot 8 of the arrangement scene's object at 0x38. */
extern "C" void DrawSongArrangementControls(ArrangementScene *scene)
{
  ((DispatchSlot8 *)&scene->vtable38)->method_8();
}
