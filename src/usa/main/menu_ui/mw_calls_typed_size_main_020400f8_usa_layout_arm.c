/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveShelf main_020400f8_usa_layout
#define gSaveWorkBuffer target_021a5d24
#define WriteShelfRecord target_020401b0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ClearAndInitRecord_0203029c target_0203029c
#define CallClearAndInitTrackData target_02031fa4
#define ClearBuffer3800_02032160 target_02032160
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

/* gSaveManager + 0x3000: SaveManager.workBuffers[0], where the shelf loads
 * creations. */
extern s32 gSaveWorkBuffer;
void SetSpriteAnimationIndex(void *image, s16 animation);
void SetControlVisibility(void *control, s32 visible);
/* Reset the work buffer for a game, a record and a comic. */
void ClearAndInitRecord_0203029c(s32);
void CallClearAndInitTrackData(M2C_UNK *);
void ClearBuffer3800_02032160(void *);
void WriteShelfRecord(Shelf *shelf);

/* Writes the shelf's record copy to the save (WriteShelfRecord), hides the item in
 * the extra slot and the extra slot's button, and resets the work buffer
 * for the shelf's kind. The items are addressed as the shelf plus i * 0x174
 * as in the retail code; media[i] compiles differently. */
void SaveShelf(Shelf *shelf) {
    s32 offset;
    s32 i;

    WriteShelfRecord(shelf);
    i = 0;
    do {
        offset = i * sizeof(ShelfMedia);
        if ((shelf->pageCount * SHELF_PAGE_SLOTS) == ((ShelfMedia *)((u8 *)shelf + offset + 0xE8))->sprite.id) {
            SetSpriteAnimationIndex(((u8 *)shelf->media) + offset + 0xC8, -1);
        }
        i += 1;
    } while (i < SHELF_ITEMS);
    SetControlVisibility(&shelf->extraSlotButton, 0);
    switch (shelf->kind) {
    case 0: /* SAVE_KIND_GAME */
        ClearAndInitRecord_0203029c((s32) &gSaveWorkBuffer);
        return;
    case 1: /* SAVE_KIND_RECORD */
        CallClearAndInitTrackData(&gSaveWorkBuffer);
        return;
    case 2: /* SAVE_KIND_COMIC */
        ClearBuffer3800_02032160(&gSaveWorkBuffer);
        return;
    }
}
