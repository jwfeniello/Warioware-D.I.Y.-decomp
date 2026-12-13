/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFrameEditorAnimation ov017_021fefd0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define PlayMotionWithCallback target_0200ee5c
#define gNoCallback target_020bfc00
#define SeekControlAnimationToEnd target_0200e360
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
u32 SeekControlAnimationToEnd(GraphicsWidgetList *);
void PlayMotionWithCallback(GraphicsWidgetList *, s32, GraphicsCallback);
void SetControlPositionAndRefresh(GraphicsWidgetList *, s32, s32);
void MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, s32, s32, u32, u8);

/* When `place` is set, puts sourceNameList at (0, 0), slides it to x 0x48 and
 * finishes the slide at once; then clears its end callback, passing
 * `mode` to PlayMotionWithCallback. */
void SetFrameEditorAnimation(GraphicsObjectMenu *menu, s32 place, s32 mode) {
    if (place != 0) {
        SetControlPositionAndRefresh(&menu->sourceNameList, 0, 0);
        MoveWidgetToAbsolutePositionAlt(&menu->sourceNameList, 0x48, 0, 8U, 4);
        SeekControlAnimationToEnd(&menu->sourceNameList);
    }
    PlayMotionWithCallback(&menu->sourceNameList, mode, gNoCallback);
}
