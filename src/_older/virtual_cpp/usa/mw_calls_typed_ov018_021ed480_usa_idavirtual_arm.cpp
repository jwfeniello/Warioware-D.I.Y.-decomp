/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08B_021ed480 ov018_021ed480_usa_idavirtual
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* The widget list object at 0x38 (vtable38); only slot 8 is called. */
struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void invoke();
};

/* Calls virtual slot 8 of the arrangement scene's object at 0x38. */
extern "C" void CallMember38Virtual08B_021ed480(ArrangementScene *scene)
{
  ((VirtualInterface0 *)&scene->vtable38)->invoke();
}
