/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelEntries ov002_021e73a0_usa_context
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define DispatchByModeType target_02041238
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* Declared without prototypes, as the matched code was compiled. */
 SetControlVisibility();
 SetEntryAnimation();
 DispatchByModeType();
extern M2C_UNK gSaveWorkBuffer;
extern M2C_UNK gSaveManagerHigh;
extern s32 gShopBooth;
extern s32 gShopKind;
extern s32 gShopSlot;

/* Shows the item panel and fills it for gShopKind. In the fourth booth,
 * itemSprites[36] shows animation `value - 0xCA` when that is 0-2 (value:
 * a halfword of entrySprites[gShopSlot + 10] at +0x140) and itemSprites[37]
 * shows when it is 0; elsewhere both are hidden. */
void RefreshMenuPanelEntries(s32 scene) {
    s32 loadSource;
    s32 frame;
    s32 visible;

    loadSource = M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB10); /* SaveManager.loadSource */
    SetControlVisibility(&((ShopScene *) scene)->itemPanel, 1);
    DispatchByModeType(&((ShopScene *) scene)->itemPanel, gShopKind, &gSaveWorkBuffer, loadSource, 1U);
    if (gShopBooth == 3) {
        /* Byte arithmetic on the int scene, as the matched code was compiled. */
        frame = M2C_FIELD((((gShopSlot + 0xA) * 0x170) + scene), s16 *, 0x927C) - 0xCA;
        if ((frame >= 0) && (frame < 3)) {
            SetControlVisibility(&((ShopScene *) scene)->itemSprites[36], 1);
            SetEntryAnimation(&((ShopScene *) scene)->itemSprites[36], 0, frame);
        } else {
            SetControlVisibility(&((ShopScene *) scene)->itemSprites[36], 0);
        }
        if (frame == 0) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility(&((ShopScene *) scene)->itemSprites[37], visible);
        return;
    }
    SetControlVisibility(&((ShopScene *) scene)->itemSprites[36], 0);
    SetControlVisibility(&((ShopScene *) scene)->itemSprites[37], 0);
}
