/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFrameEditorPanelCallback ov017_021ff044_usa_m2c_objects_sweep_sp2p4_args
#define PlayMotionWithCallback target_0200ee5c
#define JumpObjectMotionToEnd target_0200e360
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void JumpObjectMotionToEnd();
void PlayMotionWithCallback();
void PlaceDisplayObject();
void MoveDisplayObjectTo();
extern GraphicsCallback gNoCallback; /* the empty callback */

/* When place is set, puts the frame panel at (0x48, y) at once (positions
 * it at x 0, starts the move and finishes it); then calls
 * PlayMotionWithCallback on the panel with value and the empty callback. */
void SetFrameEditorPanelCallback(GraphicsObjectMenu *menu, s32 y, s32 place, s32 value) {
    if (place != 0) {
        PlaceDisplayObject(&menu->framePanel, 0, y);
        MoveDisplayObjectTo(&menu->framePanel, 0x48, y, 8, 4);
        JumpObjectMotionToEnd(&menu->framePanel);
    }
    PlayMotionWithCallback(&menu->framePanel, value, gNoCallback);
}
