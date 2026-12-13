/* The helpers are inlined into the handler (and also emitted on their own). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropShelfItem main_0203df0c_usa_Function
#define gShelfHandlers target_020c1bf4
#define SetPositionRelativeToAbsolute target_0200fd44
#define gNoCallback target_020bfc00
#define GetShelfSlotX target_020402fc
#define GetShelfSlotY target_02040340
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SwapGroupSlots target_02028a3c
#define SetControlVisibility target_0200ea20
#define FindShelfSlotAt target_0204037c
#define MoveShelfSlotCursor target_0203ff2c
#define GetSaveRecordTableEntry target_0202a41c
#define StopSoundHandle_02005be0 target_02005be0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#pragma always_inline on
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

struct ShelfReceiver {};
typedef void (ShelfReceiver::*ShelfCallback)(Shelf *);

extern "C" {
extern SceneCallback gShelfHandlers[];   /* the shelf's callback table, enum ShelfHandler */
extern SceneCallback gNoCallback;
/* The slot under a control's position, or SHELF_NO_SLOT. */
s32 FindShelfSlotAt(Shelf *shelf, MenuSprite *item);
/* Attaches the control's position to `parent` (0: the screen). */
void SetPositionRelativeToAbsolute(MenuSprite *control, void *parent);
/* The position of slot `column` of `page`: x and y (see menu_ui.h). */
s32 GetShelfSlotX(Shelf *shelf, s32 column, s32 page);
s32 GetShelfSlotY(Shelf *shelf, s32 column, s32 page);
/* Slides the control to (x, y) in `frames` frames (the last argument
 * probably the motion's curve). */
void MoveWidgetToAbsolutePositionAlt(MenuSprite *control, s32 x, s32 y, s32 frames, s32 curve);
/* Swaps two slots of kind `kind` in a save record. */
void SwapGroupSlots(struct SaveRecord *record, u32 kind, s32 from, s32 to);
void MoveShelfSlotCursor(Shelf *shelf, s32 slot);
void SetControlVisibility(void *control, s32 visible);
s32 GetSaveRecordTableEntry(struct SaveRecord *record, u32 kind, s32 slot);
void StopSoundHandle_02005be0(u8 *sound, s32 frames);
void PlaySoundEffect(u8 *sound, s32 id);
}

/* The helpers below keep the names and the parameter type (`Scene`) the
 * matched object was built with: their out-of-line copies are compared by
 * their mangled names. */
struct Scene : Shelf {};

/* The done callback of an item that slides back into `slot`: the extra
 * slot's own one, or the plain one. */
static SceneCallback SlotAnim(Scene *shelf, s32 slot) {
    if (slot == shelf->pageCount * SHELF_PAGE_SLOTS) return gShelfHandlers[SHELF_HANDLER_SETTLE_EXTRA + 2];
    return gShelfHandlers[SHELF_HANDLER_SETTLE + 2];
}
/* The same for the dropped item, which goes to the selected slot. */
static SceneCallback CursorAnim(Scene *shelf) {
    if (shelf->selected == shelf->pageCount * SHELF_PAGE_SLOTS) return gShelfHandlers[SHELF_HANDLER_SETTLE_EXTRA];
    return gShelfHandlers[SHELF_HANDLER_SETTLE];
}

/* Shelf item drop handler (SHELF_HANDLER_ITEM_DROP), for the held,
 * selected item. When it is let go over another slot the item there moves
 * to the dragged item's old slot and the two swap in the record copy
 * (SwapGroupSlots), and the dropped item becomes the selection. Then the
 * dropped item slides into the selected slot, the origin mark hides, the
 * extra slot's button is shown if it applies, SHELF_SOUND_DROP plays and
 * the scene's onDrop runs. Items in the extra slot are not attached to the
 * strip. */
extern "C" void DropShelfItem(Shelf *shelf, MenuSprite *item)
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
    s32 target = FindShelfSlotAt(shelf, item);
    if (target != SHELF_NO_SLOT) {
        for (s32 i = 0; i < SHELF_ITEMS; i++) {
            if (target != shelf->media[i].sprite.id) {
                continue;
            }
            s32 from = item->id;
            item->id = target;
            shelf->media[i].sprite.id = from;
            shelf->media[i].sprite.order = 2;

            if (from == shelf->pageCount * SHELF_PAGE_SLOTS) {
                SetPositionRelativeToAbsolute(&shelf->media[i].sprite, 0);
            } else {
                SetPositionRelativeToAbsolute(&shelf->media[i].sprite, &shelf->strip);
            }
            s32 page = from / SHELF_PAGE_SLOTS;
            s32 column = from % SHELF_PAGE_SLOTS;
            s32 x = GetShelfSlotX(shelf, column, page);
            s32 y = GetShelfSlotY(shelf, column, page);
            MoveWidgetToAbsolutePositionAlt(&shelf->media[i].sprite, x, y, 0x10, 0xc);
            shelf->media[i].sprite.step = gNoCallback;
            shelf->media[i].sprite.done = SlotAnim((Scene *)shelf, from);
            if (shelf->selected != target) {
                SwapGroupSlots(shelf->record, shelf->kind, from, target);
                shelf->selected = target;
            }
            break;
        }
        if (target == shelf->pageCount * SHELF_PAGE_SLOTS) {
            SetPositionRelativeToAbsolute(item, 0);
        } else {
            SetPositionRelativeToAbsolute(item, &shelf->strip);
        }
    }
    s32 slot = shelf->selected;
    s32 x = GetShelfSlotX(shelf, slot % SHELF_PAGE_SLOTS, slot / SHELF_PAGE_SLOTS);
    slot = shelf->selected;
    s32 y = GetShelfSlotY(shelf, slot % SHELF_PAGE_SLOTS, slot / SHELF_PAGE_SLOTS);
    MoveWidgetToAbsolutePositionAlt(item, x, y, 0x10, 0xc);
    item->done = CursorAnim((Scene *)shelf);
    item->step = gNoCallback;
    MoveShelfSlotCursor(shelf, shelf->selected);
    SetControlVisibility(&shelf->originMark, 0);
    shelf->hoverTimer = 0;
    s32 visible = 0;
    if (shelf->extraSlotEnabled != 0 && GetSaveRecordTableEntry(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY) != 0) {
        visible = 1;
    }
    SetControlVisibility(&shelf->extraSlotButton, visible);
    StopSoundHandle_02005be0(shelf->sound, 0);
    PlaySoundEffect(shelf->list.sound, SHELF_SOUND_DROP);
    shelf->dragFrames = 0;
    if (*(ShelfCallback *)&shelf->onDrop && shelf->list.receiver) {
        (((ShelfReceiver *)shelf->list.receiver)->**(ShelfCallback *)&shelf->onDrop)(shelf);
    }
}
