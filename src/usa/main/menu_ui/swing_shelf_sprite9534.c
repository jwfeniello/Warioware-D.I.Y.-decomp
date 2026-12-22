#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_graphics.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern SceneCallback gNoCallback;
u16 GetShelfSlotEntry(struct SaveRecord *record, s32 kind, s32 slot);

/* Shelf handler 3: sets sprite9534 swinging (x 0, -2, 0 at frames 0, 16
 * and 32, looping), clears its done callback and shows the extra slot's button if
 * it applies. */
void SwingShelfSprite9534(Shelf *shelf) {
    s32 visible;

    MoveMotionIntoPosition(&shelf->sprite9534);
    ClearMotion(shelf->sprite9534.motion);
    PushShownMotionKeyframe(shelf->sprite9534.motion, 0U, -1, 0, 0, 1);
    PushShownMotionKeyframe(shelf->sprite9534.motion, 0x10U, -1, -2, 0, 1);
    PushShownMotionKeyframe(shelf->sprite9534.motion, 0x20U, -1, 0, 0, 1);
    shelf->sprite9534.motionFlags |= 2;
    shelf->sprite9534.done = gNoCallback;
    if ((shelf->extraSlotEnabled != 0) && (GetShelfSlotEntry(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY) != 0)) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility(&shelf->extraSlotButton, visible);
}
