/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorOverlayControl ov017_021f7654_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define gNoCallback target_020bfc00
#define SetMotionReverse target_0200ee2c
#define MoveLeftThen target_0200f3b4_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern GraphicsCallback gNoCallback; /* the empty callback */
void SetMotionReverse(void *, s32);
void MoveLeftThen(GraphicsWidget *, s32, u32, void *, GraphicsCallback);

/* Vtable slot 16: slides modeIcon off the screen, 72 pixels to the left of its
 * place at x 32, without an end callback, and sets overlayShown (slot 17 brings
 * it back and clears it). */
void ShowEditorOverlayControl(GraphicsObjectMenu *menu) {
    void *receiver;

    receiver = menu;
    if (menu != NULL) {
        receiver = &menu->vtable38;
    }
    MoveLeftThen(&menu->modeIcon, 0x48, 8U, receiver, gNoCallback);
    SetMotionReverse(&menu->modeIcon, 0);
    menu->overlayShown = 1;
}
