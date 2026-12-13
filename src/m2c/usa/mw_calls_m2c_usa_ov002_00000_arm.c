/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollPanelUp ov002_021e007c_usa_m2c
#define IsValidSlotIndex ov002_021de4e0_usa_m2c
#define SelectSingleMenuOptionIfChanged ov002_021e20d4_usa_m2c
#define ScrollPanelReset ov002_021e00a4_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define SelectRankingBoothOption target_021e7f88
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
MoveWidgetToAbsolutePositionAlt();
PlayEntrySoundEffect_021e66b0();
SelectRankingBoothOption();
extern s32 gShopOption;

/* Moves the slide list up by 32 pixels over 8 frames (vtable slot 14). */
void ScrollPanelUp(ShopScene *scene) {
    MoveWidgetToAbsolutePositionAlt(&scene->slideList, 0, -0x20, 8, 4);
}

/* Returns 1 for stages 0-8 (DrawMenuEntryPreview gives them their own
 * kind of tile), else 0. */
s32 IsValidSlotIndex(s32 stage) {
    if ((stage >= 0) && (stage <= 8)) {
        return 1;
    }
    return 0;
}

/* Callback of an option sprite in the fourth booth: selects its option
 * unless it is already the chosen one, and plays the sound. */
void SelectSingleMenuOptionIfChanged(ShopScene *scene, MenuSprite *sprite) {
    u8 option;

    option = sprite->id;
    if (gShopOption == option) {
        return;
    }
    SelectRankingBoothOption(scene, option, 0);
    PlayEntrySoundEffect_021e66b0(scene, sprite, 0);
}

/* Moves the slide list back to y 0 over 8 frames (vtable slot 15). */
void ScrollPanelReset(ShopScene *scene) {
    MoveWidgetToAbsolutePositionAlt(&scene->slideList, 0, 0, 8, 4);
}
