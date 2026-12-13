/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressListBar ov004_021e7ca8_usa_refined
#define GetCompanyListTop target_021ea4b8
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gTouchInput target_020c97d8
#define GetTouchY target_021e7c00
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

/* Values of CompanyScene.scrollState (AdvanceMenuListScroll). */
#define SCROLL_DOWN 1              /* top row + 1 */
#define SCROLL_UP 2                /* top row - 1 */
/* A tap on the bar scrolls by a page of PAGE_ROWS rows. */
#define PAGE_ROWS 3
/* widgets[0] (the list position) moves this far for one row, over
 * SCROLL_FRAMES frames. */
#define ROW_DOWN_Y (-0x24)
#define ROW_UP_Y 0x1C
#define SCROLL_FRAMES 3

extern s32 gTouchInput;
extern u8 gCompanyRoom;
s16 GetCompanyListTop(CompanyScene *, u8);
u16 GetTouchY(s32 *touch);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(MenuWidget *, s16, s32, u16, u8);

/* The list's bar tapped (listSprites[0]): below the handle it scrolls a
 * page down, above it a page up (scrollPending), starting with one row
 * unless the list is already at that end. */
void PressListBar(CompanyScene *scene) {
    u8 room;
    s16 handleY;

    handleY = scene->listSprites[1].screenY;
    room = gCompanyRoom;
    if ((s32) handleY < (s32) GetTouchY(&gTouchInput)) {
        scene->scrollPending = -PAGE_ROWS;
        if (scene->listLastTop != GetCompanyListTop(scene, room)) {
            scene->scrollState = SCROLL_DOWN;
            MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, ROW_DOWN_Y, SCROLL_FRAMES, 1U);
        }
        PlaySoundEffect(scene->base.sounds[0], COMPANY_SOUND_PAGE);
        return;
    }
    scene->scrollPending = PAGE_ROWS;
    if (GetCompanyListTop(scene, room) != 0) {
        scene->scrollState = SCROLL_UP;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, ROW_UP_Y, SCROLL_FRAMES, 1U);
    }
    PlaySoundEffect(scene->base.sounds[0], COMPANY_SOUND_PAGE);
}
