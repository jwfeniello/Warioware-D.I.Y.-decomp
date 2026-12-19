/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPreviousShelfPage main_0203e670_usa_Function
#define gKeyInput target_020c975c
#define __dynamic_cast target_020b6384
#define PushAnimationChangeKeyframe target_0200d730
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define SetEntryAnimation target_02011960
#define ClearMotion target_0200d814
#define GetDisplayObjectX target_0200eed4
#define ClampInt_0203e654 target_0203e654
#define PlaySoundEffect target_02005ba4
#define MoveDisplayObjectTo target_0200f084
#define MoveDisplayObjectToObject target_0200f144
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
/* gKeyInput: word 0 probably the held buttons; valid while byte 0x78 is set. */
extern u8 gKeyInput[];
extern u8 gTypeInfoCDisplayObject[];              /* RTTI of the control classes (__dynamic_cast to CSprite) */
extern u8 gTypeInfoCSprite[];
MenuSprite *__dynamic_cast(MenuSprite *object, void *from, void *to, s32 offset);
void SetEntryAnimation(MenuSprite *sprite, s32 a, s32 b);
void ClearMotion(u8 *motion);
/* Adds a keyframe at `time` showing animation `animation`. */
void PushAnimationChangeKeyframe(u8 *motion, s32 time, s32 animation);
s32 GetDisplayObjectX(void *control);
void ClampInt_0203e654(s32 *value, s32 low, s32 high);
void PlaySoundEffect(u8 *sound, s32 id);
void MoveDisplayObjectTo(void *control, s32 x, s32 y, s32 frames, s32 curve);
void MoveDisplayObjectToObject(void *sprite, void *target, s32 frames, s32 curve);
}

struct ShelfReceiver;
typedef void (ShelfReceiver::*ShelfCallback)(Shelf *shelf);
#define HELD_BUTTONS() (gKeyInput[0x78] != 0 ? *(u32 *)gKeyInput : 0)

/* Shelf previous-page handler (the previous arrow's callback9C,
 * SHELF_HANDLER_PREVIOUS_PAGE; also Left or Y, and a dragged item hovering
 * on the arrow). Unless on the first page or Right or A is held: animates
 * the arrow, turns to the page left of the strip's current scroll, plays
 * the arrow's press sound if the page changed, scrolls the strip, moves
 * the tab marker and runs the scene's onPageChange. */
extern "C" void ShowPreviousShelfPage(Shelf *shelf, MenuSprite *arrow)
{
    if (shelf->page <= 0) {
        return;
    }
    u32 held = HELD_BUTTONS();
    if (held & SHELF_KEYS_NEXT) {
        return;
    }
    MenuSprite *sprite = arrow;
    if (sprite != 0) {
        sprite = __dynamic_cast(sprite, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    const MenuLayout *layout = sprite->layout;
    SetEntryAnimation(sprite, 0, 1);
    ClearMotion(sprite->motion);
    PushAnimationChangeKeyframe(sprite->motion, 0, SHELF_ANIM_PREVIOUS + 1);
    PushAnimationChangeKeyframe(sprite->motion, 8, SHELF_ANIM_PREVIOUS);
    s32 page = (-GetDisplayObjectX(&shelf->strip) + SHELF_PAGE_WIDTH - 1) / SHELF_PAGE_WIDTH - 1;
    ClampInt_0203e654(&page, 0, shelf->pageCount - 1);
    if (page != shelf->page && layout->pressSound != MENU_NO_SOUND) {
        PlaySoundEffect(shelf->list.sound, layout->pressSound);
    }
    shelf->page = page;
    MoveDisplayObjectTo(&shelf->strip, (s16)(-shelf->page * SHELF_PAGE_WIDTH), -2, 8, 4);
    MoveDisplayObjectToObject(&shelf->buttons[SHELF_BUTTON_MARKER], &shelf->buttons[shelf->page], 8, 4);
    shelf->hoverTimer = 0;
    if (*(ShelfCallback *)&shelf->onPageChange != 0 && shelf->list.receiver != 0) {
        (((ShelfReceiver *)shelf->list.receiver)->**(ShelfCallback *)&shelf->onPageChange)(shelf);
    }
}
