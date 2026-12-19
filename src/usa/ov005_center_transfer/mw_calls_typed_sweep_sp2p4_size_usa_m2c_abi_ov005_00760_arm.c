/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveSelectionMark ov005_022026f8_usa_m2c_abi_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
/* NAMES END */
#include "wwdiy/center_exchange.h"
void SetControlVisibility();
void PlaceDisplayObject();
void MoveDisplayObjectTo();
#define SELECTION_MARKS 0x27EC0        /* CenterScene.selectionMarks */

/* Moves one copy of the red frame to a control: in 8 frames, or at once if it
 * was hidden. */
void MoveSelectionMark(CenterScene *scene, MenuSprite *control, int index) {
    MenuSprite *frame;

    if (control != 0) {
        frame = (void *) (index * (int) sizeof(MenuSprite)) + (int) ((void *) scene + SELECTION_MARKS);
        if (((unsigned int) (frame->flags << 0x1C) >> 0x1F) == 0) {
            PlaceDisplayObject(frame, control->x, control->y);
            SetControlVisibility(frame, 1);
            return;
        }
        MoveDisplayObjectTo(frame, control->x, control->y, 8, 4);
    }
}
