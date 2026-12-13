/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFrameEditorPanelCallback ov017_021ff044_usa_m2c_objects_sweep_sp2p4_args
#define PlayMotionWithCallback target_0200ee5c
#define SeekControlAnimationToEnd target_0200e360
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

M2C_UNK SeekControlAnimationToEnd();
M2C_UNK PlayMotionWithCallback();
M2C_UNK SetControlPositionAndRefresh();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
extern GraphicsCallback gNoCallback; /* the empty callback */

/* When place is set, puts the frame panel at (0x48, y) at once (positions
 * it at x 0, starts the move and finishes it); then calls
 * PlayMotionWithCallback on the panel with value and the empty callback. */
void SetFrameEditorPanelCallback(GraphicsObjectMenu *menu, M2C_UNK y, s32 place, M2C_UNK value) {
    if (place != 0) {
        SetControlPositionAndRefresh(&menu->framePanel, 0, y);
        MoveWidgetToAbsolutePositionAlt(&menu->framePanel, 0x48, y, 8, 4);
        SeekControlAnimationToEnd(&menu->framePanel);
    }
    PlayMotionWithCallback(&menu->framePanel, value, gNoCallback);
}
