/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMessageBoard ov009_021deafc_usa_cppvirtual
/* NAMES END */
#include "wwdiy/message_board.h"

/* The scene's control (base.control) seen as a C++ object: only its
 * virtual slot 8 is called here, DrawWidgetChildren in the control's
 * vtable (vtable_CBrowser). */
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

/* Slot 9 of the scene's vtable (vtable_CBrowser_021e1e80): calls the control's
 * DrawWidgetChildren, so it probably draws the screen. */
extern "C" void DrawMessageBoard(MessageBoard *board)

{
  ((DispatchSlot8 *)&board->base.control)->method_8();
  return;
}
