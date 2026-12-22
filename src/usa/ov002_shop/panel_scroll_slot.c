typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"

/* Declared without prototypes, as the matched code was compiled. */
MoveDisplayObjectTo();
PlayShopButtonSound();
SelectRankingBoothOption();

/* Moves the slide list up by 32 pixels over 8 frames (vtable slot 14). */
void ScrollPanelUp(ShopScene *scene) {
    MoveDisplayObjectTo(&scene->slideList, 0, -0x20, 8, 4);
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
    PlayShopButtonSound(scene, sprite, 0);
}

/* Moves the slide list back to y 0 over 8 frames (vtable slot 15). */
void ScrollPanelReset(ShopScene *scene) {
    MoveDisplayObjectTo(&scene->slideList, 0, 0, 8, 4);
}
