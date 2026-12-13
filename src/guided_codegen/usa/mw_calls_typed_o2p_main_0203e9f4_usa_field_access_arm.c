/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwingShelfSprite9534 main_0203e9f4_usa_field_access
#define StartWidgetMotionDefault target_0200d75c
#define gNoCallback target_020bfc00
#define GetSaveRecordTableEntry target_0202a41c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern SceneCallback gNoCallback;
u16 GetSaveRecordTableEntry(struct SaveRecord *record, s32 kind, s32 slot);
/* Adds a keyframe at `time` to a motion: position (x, y), curve `mode`. */
void StartWidgetMotionDefault(u8 *motion, u8 time, s32 a, s32 x, s32 y, s32 mode);
void UpdateAnimationTimer(u8 *motion);
void SetControlVisibility(void *control, s32 visible);
void SaveWidgetPositionAndReset(MenuSprite *sprite);

/* Shelf handler 3: sets sprite9534 swinging (x 0, -2, 0 at frames 0, 16
 * and 32, looping), clears its done callback and shows the extra slot's button if
 * it applies. */
void SwingShelfSprite9534(Shelf *shelf) {
    s32 visible;

    SaveWidgetPositionAndReset(&shelf->sprite9534);
    UpdateAnimationTimer(shelf->sprite9534.motion);
    StartWidgetMotionDefault(shelf->sprite9534.motion, 0U, -1, 0, 0, 1);
    StartWidgetMotionDefault(shelf->sprite9534.motion, 0x10U, -1, -2, 0, 1);
    StartWidgetMotionDefault(shelf->sprite9534.motion, 0x20U, -1, 0, 0, 1);
    shelf->sprite9534.motionFlags |= 2;
    shelf->sprite9534.done = gNoCallback;
    if ((shelf->extraSlotEnabled != 0) && (GetSaveRecordTableEntry(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY) != 0)) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility(&shelf->extraSlotButton, visible);
}
