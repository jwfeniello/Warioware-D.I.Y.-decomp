/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShopItemPanel ov002_021e73a0_usa_context
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define DrawCreationCase target_02041238
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef int s32;
typedef short s16;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

/* Declared without prototypes, as the matched code was compiled. */
s32 SetControlVisibility();
s32 SetEntryAnimation();
s32 DrawCreationCase();
extern s32 gSaveWorkBuffer;
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gShopBooth;
extern s32 gShopKind;
extern s32 gShopSlot;

/* Shows the item panel and fills it for gShopKind. In the fourth booth,
 * itemSprites[36] shows animation `value - 0xCA` when that is 0-2 (value:
 * a halfword of entrySprites[gShopSlot + 10] at +0x140) and itemSprites[37]
 * shows when it is 0; elsewhere both are hidden. */
void ShowShopItemPanel(ShopScene *scene) {
    s32 loadSource;
    s32 frame;
    s32 visible;

    loadSource = gSaveManagerHigh.loadSource; /* SaveManager.loadSource */
    SetControlVisibility(&scene->itemPanel, 1);
    DrawCreationCase(&scene->itemPanel, gShopKind, &gSaveWorkBuffer, loadSource, 1U);
    if (gShopBooth == 3) {
        /* Byte arithmetic on the int scene, as the matched code was compiled. */
        frame = *(s16 *)((((gShopSlot + 0xA) * 0x170) + (s32) scene) + 0x927C) - 0xCA;
        if ((frame >= 0) && (frame < 3)) {
            SetControlVisibility(&scene->itemSprites[36], 1);
            SetEntryAnimation(&scene->itemSprites[36], 0, frame);
        } else {
            SetControlVisibility(&scene->itemSprites[36], 0);
        }
        visible = frame == 0;
        SetControlVisibility(&scene->itemSprites[37], visible);
        return;
    }
    SetControlVisibility(&scene->itemSprites[36], 0);
    SetControlVisibility(&scene->itemSprites[37], 0);
}
