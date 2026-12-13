/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HoldShelfItem main_0203e2dc_usa_Function
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern "C" {
extern u8 gTouchInput[];
s16 *GetTouchHistoryEntry(u8 *touch, s32 index);
void UpdateAnimationTimer(u8 *motion);
/* Adds a keyframe at `time` to a motion: position (x, y), curve `mode`. */
void StartWidgetMotionDefault(u8 *motion, s32 time, s32 a, s32 x, s32 y, s32 mode);
}

/* The sprite class's virtual methods up to slot 11, which tells whether
 * the touch is over the sprite, probably. */
class SpriteMethods {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual s32 IsTouched();
};
#define IS_TOUCHED(sprite) (((SpriteMethods *)(sprite))->IsTouched())

/* Shelf item hold handler (SHELF_HANDLER_ITEM_HOLD), every frame while the
 * selected item is held. After SHELF_DRAG_DELAY frames it finds the page
 * arrow or tab under the touch (next, previous, then tabs 0-4), restarts
 * the hover timer when that changed, and moves the item from where it is
 * to the touch position in four frames. */
extern "C" void HoldShelfItem(Shelf *shelf, MenuSprite *item)
{
    if (shelf->dragEnabled == 0) {
        return;
    }
    if (MENU_HELD_BITS(item)->held == 0) {
        return;
    }
    if (shelf->selected != item->id) {
        return;
    }
    if (shelf->dragFrames <= SHELF_DRAG_DELAY) {
        shelf->dragFrames++;
        return;
    }
    MenuSprite *previous = shelf->hoverButton;
    if (IS_TOUCHED(&shelf->buttons[SHELF_BUTTON_NEXT])) {
        shelf->hoverButton = &shelf->buttons[SHELF_BUTTON_NEXT];
    } else if (IS_TOUCHED(&shelf->buttons[SHELF_BUTTON_PREVIOUS])) {
        shelf->hoverButton = &shelf->buttons[SHELF_BUTTON_PREVIOUS];
    } else if (IS_TOUCHED(&shelf->buttons[0])) {
        shelf->hoverButton = &shelf->buttons[0];
    } else if (IS_TOUCHED(&shelf->buttons[1])) {
        shelf->hoverButton = &shelf->buttons[1];
    } else if (IS_TOUCHED(&shelf->buttons[2])) {
        shelf->hoverButton = &shelf->buttons[2];
    } else if (IS_TOUCHED(&shelf->buttons[3])) {
        shelf->hoverButton = &shelf->buttons[3];
    } else if (IS_TOUCHED(&shelf->buttons[4])) {
        shelf->hoverButton = &shelf->buttons[4];
    } else {
        shelf->hoverButton = 0;
    }
    if (shelf->hoverButton != previous) {
        shelf->hoverTimer = 1;
    }
    s32 touch = item->touchIndex;
    s32 touchX = GetTouchHistoryEntry(gTouchInput, touch)[0];
    s32 touchY = GetTouchHistoryEntry(gTouchInput, touch)[1];
    s32 x = item->motionX;
    s32 y = item->motionY;
    UpdateAnimationTimer(item->motion);
    StartWidgetMotionDefault(item->motion, 0, -1, x, y, 4);
    StartWidgetMotionDefault(item->motion, 4, -1, touchX, touchY, 0);
}
