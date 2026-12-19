/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShelfItem main_0203dca8_usa_Function
#define gTouchInput target_020c97d8
#define __dynamic_cast target_020b6384
#define GetShelfSlotX target_020402fc
#define GetShelfSlotY target_02040340
#define GetTouchHistoryEntry target_02005950
#define SetControlVisibility target_0200ea20
#define gShelfHandlers target_020c1bf4
#define gNoCallback target_020bfc00
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define ClearMotion target_0200d814
#define GetDisplayObjectY target_0200eeec
#define GetDisplayObjectX target_0200eed4
#define SetMotionOffset target_0200e560
#define PlaceDisplayObject target_0200ef44
#define PlaySoundOnce target_02005bbc
#define MoveShelfSlotCursor target_0203ff2c
#define RequestShelfLoad target_0203ed90
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern u8 gTouchInput[];
extern SceneCallback gShelfHandlers[];   /* the shelf's callback table, enum ShelfHandler */
extern SceneCallback gNoCallback;
extern u8 gTypeInfoCDisplayObject[];              /* RTTI of the control classes (__dynamic_cast to CSprite) */
extern u8 gTypeInfoCSprite[];
/* The position of slot `column` (0-17) of `page` on the strip; the extra
 * slot's position for page >= pageCount. GetShelfSlotX returns x,
 * GetShelfSlotY y. */
s32 GetShelfSlotX(Shelf *shelf, s32 column, s32 page);
s32 GetShelfSlotY(Shelf *shelf, s32 column, s32 page);
void ClearMotion(u8 *motion);
s32 GetDisplayObjectY(void *control);
s32 GetDisplayObjectX(void *control);
s16 *GetTouchHistoryEntry(u8 *touch, s32 index);
void SetMotionOffset(MenuSprite *sprite, s32 x, s32 y);
MenuSprite *__dynamic_cast(MenuSprite *object, void *from, void *to, s32 offset);
void SetControlVisibility(void *control, s32 visible);
void PlaceDisplayObject(void *control, s32 x, s32 y);
void PlaySoundOnce(u8 *sound, s32 id);
void MoveShelfSlotCursor(Shelf *shelf, s32 slot);
/* Starts loading the selected creation, probably (SHELF_HANDLER_PREVIEW). */
void RequestShelfLoad(Shelf *shelf);
void PlaySoundEffect(u8 *sound, s32 id);
}

/* A shelf item split at 0x100, as the retail code addresses its OAM
 * attributes (media[i] + 0x100 + 0x64); media[i].sprite.attributes
 * compiles differently. */
struct ShelfMediaHalves {
    u8 front[0x100];
    struct {
        u8 pad[0x164 - 0x100];
        u16 attributes;    /* MenuSprite.attributes */
        u8 pad166[0x174 - 0x166];
    } back;
};

/* Shelf item press handler (SHELF_HANDLER_ITEM_PRESS). An item on another
 * page than the one shown (other than the extra slot's) cannot be held.
 * Otherwise every item goes back to its drawing order and priority; when
 * dragging is enabled the pressed item comes to the front, follows the
 * touch (SHELF_HANDLER_DRAG) and the origin mark shows its slot. The slot
 * cursor moves to the item; pressing the selected item again starts the
 * drag at once, pressing another selects it, starts its load and plays
 * SHELF_SOUND_SELECT. */
extern "C" void PressShelfItem(Shelf *shelf, MenuSprite *item)
{
    s32 slot = item->id;
    s32 page = slot / SHELF_PAGE_SLOTS;
    if (shelf->page != page && slot != shelf->pageCount * SHELF_PAGE_SLOTS) {
        item->flags21 &= ~MENU_CONTROL_HELD;
        return;
    }
    s32 column = slot % SHELF_PAGE_SLOTS;
    s32 x = GetShelfSlotX(shelf, column, slot / SHELF_PAGE_SLOTS);
    s32 y = GetShelfSlotY(shelf, column, slot / SHELF_PAGE_SLOTS);
    for (s32 i = 0; i < SHELF_ITEMS; i++) {
        shelf->media[i].sprite.order = i + 3;
        ((ShelfMediaHalves *)shelf->media)[i].back.attributes &= ~SCENE_SPRITE_PRIORITY_MASK;
    }
    if (shelf->dragEnabled != 0) {
        item->order = 1;
        ClearMotion(item->motion);
        /* Make the item's position absolute while it follows the touch. */
        u8 *parent = (u8 *)item->parent;
        if (parent != (u8 *)&shelf->strip) {
            item->x = 0;
            item->y = 0;
        } else {
            s16 parentY = -GetDisplayObjectY(parent);
            s32 parentX = -GetDisplayObjectX(item->parent);
            item->x = parentX;
            item->y = parentY;
        }
        s32 touch = item->touchIndex;
        s32 touchX = GetTouchHistoryEntry(gTouchInput, touch)[0];
        s32 touchY = GetTouchHistoryEntry(gTouchInput, touch)[1];
        SetMotionOffset(item, touchX, touchY);
        item->step = gShelfHandlers[SHELF_HANDLER_DRAG];
        item->done = gNoCallback;
        MenuSprite *sprite = item;
        if (sprite != 0) {
            sprite = __dynamic_cast(sprite, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
        }
        sprite->attributes = (sprite->attributes & ~SCENE_SPRITE_PRIORITY_MASK) | SCENE_SPRITE_PRIORITY_MASK;
        SetControlVisibility(&shelf->originMark, slot != shelf->pageCount * SHELF_PAGE_SLOTS);
        PlaceDisplayObject(&shelf->originMark, x, y);
        PlaySoundOnce(shelf->sound, SHELF_SOUND_GRAB);
    }
    MoveShelfSlotCursor(shelf, slot);
    shelf->dragFrames = 0;
    shelf->hoverTimer = 0;
    SetControlVisibility(&shelf->extraSlotButton, 0);
    if (shelf->selected == slot) {
        shelf->dragFrames = SHELF_DRAG_DELAY;
        return;
    }
    shelf->selected = slot;
    shelf->hoverSlot = slot;
    RequestShelfLoad(shelf);
    PlaySoundEffect(shelf->list.sound, SHELF_SOUND_SELECT);
}
