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
