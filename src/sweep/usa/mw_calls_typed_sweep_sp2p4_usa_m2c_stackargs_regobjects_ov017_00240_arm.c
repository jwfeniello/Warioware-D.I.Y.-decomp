/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorOverlayControl ov017_021f7654_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define StartSlideInFromLeft target_0200f3b4_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern GraphicsCallback gNoCallback; /* the empty callback */
void SetAnimationActive(void *, s32);
void StartSlideInFromLeft(GraphicsWidget *, s32, u32, void *, GraphicsCallback);

/* Slides modeIcon in to x 0x48 with no end callback (receiver: the
 * scene's control at 0x38), deactivates it and sets overlayShown. */
void ShowEditorOverlayControl(GraphicsObjectMenu *menu) {
    void *receiver;

    receiver = menu;
    if (menu != NULL) {
        receiver = &menu->vtable38;
    }
    StartSlideInFromLeft(&menu->modeIcon, 0x48, 8U, receiver, gNoCallback);
    SetAnimationActive(&menu->modeIcon, 0);
    menu->overlayShown = 1;
}
